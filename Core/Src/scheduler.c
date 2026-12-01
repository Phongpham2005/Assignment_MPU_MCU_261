/*
 * scheduler.c - Cooperative scheduler dung mang da sap xep (delta list)
 *
 * Y tuong:
 *  - Mang SCH_tasks_G luon duoc sap theo thu tu chay: [0] la task chay som nhat.
 *  - Moi task chi luu Delay TUONG DOI so voi task dung ngay truoc no.
 *  => SCH_Update chi can giam Delay cua task dau mang: O(1).
 *  Viec tim vi tri chen (O(n)) nam trong SCH_Add_Task, chay o while(1), khong nam trong ngat.
 */
#include "main.h"
#include "scheduler.h"

typedef struct {
    void (*pTask)(void);   /* con tro toi ham task                    */
    uint32_t Delay;        /* so tick con lai (tuong doi)             */
    uint32_t Period;       /* chu ky (tick), 0 = one-shot task        */
    uint8_t  RunMe;        /* 1 = task da den han, cho dispatcher chay */
    uint32_t TaskID;
} sTask;

static sTask    SCH_tasks_G[SCH_MAX_TASKS];
static uint32_t SCH_count  = 0;    /* so task dang co trong mang */
static uint32_t SCH_nextID = 1;

/* Chen task vao dung vi tri theo thoi gian. Tra ve id, hoac NO_TASK_ID neu mang day. */
static uint32_t SCH_Insert(void (*pFunc)(void), uint32_t delay, uint32_t period, uint32_t id) {
    uint32_t pos = 0;

    if (SCH_count >= SCH_MAX_TASKS) return NO_TASK_ID;

    /* Di qua cac task chay truoc minh, tru dan Delay cua chung */
    while (pos < SCH_count && delay >= SCH_tasks_G[pos].Delay) {
        delay -= SCH_tasks_G[pos].Delay;
        pos++;
    }
    /* Don cac task phia sau lui 1 o */
    for (uint32_t i = SCH_count; i > pos; i--) {
        SCH_tasks_G[i] = SCH_tasks_G[i - 1];
    }
    SCH_tasks_G[pos].pTask  = pFunc;
    SCH_tasks_G[pos].Delay  = delay;
    SCH_tasks_G[pos].Period = period;
    SCH_tasks_G[pos].RunMe  = (pos == 0 && delay == 0) ? 1 : 0;
    SCH_tasks_G[pos].TaskID = id;
    SCH_count++;

    /* Task ngay sau gio chi con cho them phan chenh lech */
    if (pos + 1 < SCH_count) {
        SCH_tasks_G[pos + 1].Delay -= delay;
    }
    return id;
}

/* Go task o vi tri pos ra khoi mang */
static void SCH_Remove(uint32_t pos) {
    /* Tra lai thoi gian cho task ngay sau de cac task con lai khong bi lech */
    if (pos + 1 < SCH_count) {
        SCH_tasks_G[pos + 1].Delay += SCH_tasks_G[pos].Delay;
    }
    for (uint32_t i = pos; i + 1 < SCH_count; i++) {
        SCH_tasks_G[i] = SCH_tasks_G[i + 1];
    }
    SCH_count--;

    /* Task moi len dau mang ma khong phai cho them thi cung da den han */
    if (pos == 0 && SCH_count > 0 && SCH_tasks_G[0].Delay == 0) {
        SCH_tasks_G[0].RunMe = 1;
    }
}

void SCH_Init(void) {
    SCH_count  = 0;
    SCH_nextID = 1;
}

/* Goi trong ngat timer moi 10 ms. Chi xu ly task dau mang: O(1) */
void SCH_Update(void) {
    if (SCH_count == 0) return;
    if (SCH_tasks_G[0].Delay > 0) SCH_tasks_G[0].Delay--;
    if (SCH_tasks_G[0].Delay == 0) SCH_tasks_G[0].RunMe = 1;
}

uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD) {
    uint32_t id;

    __disable_irq();              /* khong cho ngat chen vao khi dang sua mang */
    id = SCH_Insert(pFunc, DELAY, PERIOD, SCH_nextID);
    if (id != NO_TASK_ID) SCH_nextID++;
    __enable_irq();
    return id;
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
    uint8_t found = 0;

    __disable_irq();
    for (uint32_t i = 0; i < SCH_count; i++) {
        if (SCH_tasks_G[i].TaskID == taskID) {
            SCH_Remove(i);
            found = 1;
            break;
        }
    }
    __enable_irq();
    return found;
}

/* Goi trong while(1): chay tat ca task da den han */
void SCH_Dispatch_Tasks(void) {
    while (SCH_count > 0 && SCH_tasks_G[0].RunMe > 0) {
        sTask task;

        __disable_irq();
        task = SCH_tasks_G[0];
        SCH_Remove(0);                          /* xoa task khoi dau mang */
        if (task.Period > 0) {                  /* task dinh ky: them lai voi Delay = Period */
            SCH_Insert(task.pTask, task.Period, task.Period, task.TaskID);
        }                                       /* one-shot (Period = 0): khong them lai */
        __enable_irq();

        (*task.pTask)();                        /* chay task */
    }
}
