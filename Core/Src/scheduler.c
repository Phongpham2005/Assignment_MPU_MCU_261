/*
 * scheduler.c
 *
 * O(1) cooperative delta-queue task scheduler implemented over a sorted array.
 * - SCH_Update() runs in O(1) time by touching only the head element.
 * - SCH_Add_Task() inserts tasks in sorted order with relative (delta) delays.
 * - SCH_Delete_Task() removes any task by unique TaskID while preserving
 *   remaining tasks' absolute execution times.
 * - Shared queue mutations are guarded by PRIMASK critical sections.
 */

#include "scheduler.h"
#include <stddef.h>

#ifdef SCH_UNIT_TEST
static inline uint32_t sch_enter_critical(void) {
    return 0U;
}

static inline void sch_exit_critical(uint32_t primask) {
    (void)primask;
}
#else
#include "main.h"

static inline uint32_t sch_enter_critical(void) {
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}

static inline void sch_exit_critical(uint32_t primask) {
    __set_PRIMASK(primask);
}
#endif

static sTask    SCH_tasks_G[SCH_MAX_TASKS];
static uint32_t SCH_count    = 0U;
static uint32_t next_task_id = 1U;

static void sch_clear_slot(uint32_t idx) {
    SCH_tasks_G[idx].pTask  = NULL;
    SCH_tasks_G[idx].Delay  = 0U;
    SCH_tasks_G[idx].Period = 0U;
    SCH_tasks_G[idx].RunMe  = 0U;
    SCH_tasks_G[idx].TaskID = NO_TASK_ID;
}

/* Allocate a unique non-zero TaskID (must be called inside critical section) */
static uint32_t sch_allocate_task_id_locked(void) {
    while (1) {
        uint32_t id = next_task_id++;
        if (id == NO_TASK_ID) {
            id = next_task_id++;
        }

        uint8_t exists = 0U;
        for (uint32_t i = 0U; i < SCH_count; i++) {
            if (SCH_tasks_G[i].TaskID == id) {
                exists = 1U;
                break;
            }
        }

        if (!exists) {
            return id;
        }
    }
}

/* Insert a task into the sorted delta-queue (must be called inside critical section) */
static uint32_t sch_insert_task_locked(void (*pFunc)(void),
                                       uint32_t DELAY,
                                       uint32_t PERIOD,
                                       uint32_t taskID) {
    if (SCH_count >= SCH_MAX_TASKS || pFunc == NULL) {
        return NO_TASK_ID;
    }

    uint32_t remaining_delay = DELAY;
    uint32_t index           = 0U;

    /* Find insertion point; equal delays preserve FIFO insertion order */
    while (index < SCH_count && remaining_delay >= SCH_tasks_G[index].Delay) {
        remaining_delay -= SCH_tasks_G[index].Delay;
        index++;
    }

    /* Shift trailing tasks one position to the right */
    for (uint32_t i = SCH_count; i > index; i--) {
        SCH_tasks_G[i] = SCH_tasks_G[i - 1U];
    }

    /* Adjust relative delay of the task immediately following the inserted one */
    if (index < SCH_count) {
        SCH_tasks_G[index + 1U].Delay -= remaining_delay;
    }

    SCH_tasks_G[index].pTask  = pFunc;
    SCH_tasks_G[index].Delay  = remaining_delay;
    SCH_tasks_G[index].Period = PERIOD;
    SCH_tasks_G[index].RunMe  = (index == 0U && remaining_delay == 0U) ? 1U : 0U;
    SCH_tasks_G[index].TaskID = taskID;

    SCH_count++;
    return taskID;
}

void SCH_Init(void) {
    uint32_t primask = sch_enter_critical();
    SCH_count        = 0U;
    next_task_id     = 1U;
    for (uint32_t i = 0U; i < SCH_MAX_TASKS; i++) {
        sch_clear_slot(i);
    }
    sch_exit_critical(primask);
}

/* O(1) update: only updates the head task */
void SCH_Update(void) {
    if (SCH_count == 0U) {
        return;
    }

    if (SCH_tasks_G[0].Delay > 0U) {
        SCH_tasks_G[0].Delay--;
    }

    if (SCH_tasks_G[0].Delay == 0U) {
        SCH_tasks_G[0].RunMe = 1U;
    }
}

uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD) {
    if (pFunc == NULL) {
        return NO_TASK_ID;
    }

    uint32_t primask = sch_enter_critical();
    uint32_t taskID  = NO_TASK_ID;

    if (SCH_count < SCH_MAX_TASKS) {
        uint32_t newID = sch_allocate_task_id_locked();
        taskID = sch_insert_task_locked(pFunc, DELAY, PERIOD, newID);
    }

    sch_exit_critical(primask);
    return taskID;
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
    if (taskID == NO_TASK_ID) {
        return 0U;
    }

    uint32_t primask = sch_enter_critical();
    uint32_t pos     = SCH_count;

    for (uint32_t i = 0U; i < SCH_count; i++) {
        if (SCH_tasks_G[i].TaskID == taskID) {
            pos = i;
            break;
        }
    }

    if (pos >= SCH_count) {
        sch_exit_critical(primask);
        return 0U;
    }

    uint8_t removed_runme = SCH_tasks_G[pos].RunMe;

    /* Preserve absolute firing time of the next task in the delta-queue */
    if (pos + 1U < SCH_count) {
        SCH_tasks_G[pos + 1U].Delay += SCH_tasks_G[pos].Delay;
    }

    for (uint32_t i = pos; i + 1U < SCH_count; i++) {
        SCH_tasks_G[i] = SCH_tasks_G[i + 1U];
    }

    SCH_count--;
    sch_clear_slot(SCH_count);

    /* If a ready head task was removed and the new head is also due, propagate RunMe */
    if (pos == 0U && removed_runme > 0U && SCH_count > 0U && SCH_tasks_G[0].Delay == 0U) {
        SCH_tasks_G[0].RunMe = 1U;
    }

    sch_exit_critical(primask);
    return 1U;
}

void SCH_Dispatch_Tasks(void) {
    while (1) {
        sTask   currentTask = {0};
        uint8_t hasTask     = 0U;

        uint32_t primask = sch_enter_critical();
        if (SCH_count > 0U && SCH_tasks_G[0].RunMe > 0U) {
            currentTask = SCH_tasks_G[0];
            hasTask     = 1U;

            /* Pop head task before running callback to avoid ISR/re-entrancy corruption */
            for (uint32_t i = 0U; i + 1U < SCH_count; i++) {
                SCH_tasks_G[i] = SCH_tasks_G[i + 1U];
            }
            SCH_count--;
            sch_clear_slot(SCH_count);

            /* Propagate RunMe to subsequent tasks expiring at the exact same tick */
            if (SCH_count > 0U && SCH_tasks_G[0].Delay == 0U) {
                SCH_tasks_G[0].RunMe = 1U;
            }

            /* Re-queue periodic tasks with original TaskID so self-deletion inside pTask works */
            if (currentTask.Period > 0U) {
                sch_insert_task_locked(currentTask.pTask,
                                       currentTask.Period,
                                       currentTask.Period,
                                       currentTask.TaskID);
            }
        }
        sch_exit_critical(primask);

        if (!hasTask) {
            break;
        }

        if (currentTask.pTask != NULL) {
            currentTask.pTask();
        }
    }
}
