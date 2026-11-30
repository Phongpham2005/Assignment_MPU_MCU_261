/*
 * scheduler.h
 *
 * O(1) cooperative delta-queue task scheduler (10 ms tick).
 */

#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#include <stdint.h>

#define SCH_MAX_TASKS 40U
#define SCH_TICK_MS   10U
#define NO_TASK_ID    0U

typedef struct {
    void     (*pTask)(void);  /* Pointer to task callback function */
    uint32_t Delay;           /* Relative ticks remaining after previous task */
    uint32_t Period;          /* Repeat period in ticks (0 = one-shot task) */
    uint8_t  RunMe;           /* Non-zero when task is ready to execute */
    uint32_t TaskID;          /* Unique task identifier (NO_TASK_ID = invalid) */
} sTask;

void     SCH_Init(void);
uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD);
uint8_t  SCH_Delete_Task(uint32_t taskID);
void     SCH_Update(void);          /* O(1), call inside timer ISR (TIM2) */
void     SCH_Dispatch_Tasks(void);  /* Call repeatedly inside while(1) */

#endif /* INC_SCHEDULER_H_ */
