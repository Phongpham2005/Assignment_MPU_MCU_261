/*
 * scheduler.h - Cooperative scheduler, SCH_Update co do phuc tap O(1)
 *
 * DELAY va PERIOD tinh bang TICK (1 tick = 10 ms, la chu ky ngat TIM2).
 * PERIOD = 0: task chi chay 1 lan (one-shot) roi tu bi xoa.
 */
#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#include <stdint.h>

#define SCH_MAX_TASKS   16
#define NO_TASK_ID      0     /* gia tri tra ve khi khong them duoc task */

void     SCH_Init(void);
uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD);
uint8_t  SCH_Delete_Task(uint32_t taskID);   /* 1 = da xoa, 0 = khong tim thay */
void     SCH_Update(void);                   /* goi trong ngat timer            */
void     SCH_Dispatch_Tasks(void);           /* goi trong while(1)              */

#endif /* INC_SCHEDULER_H_ */
