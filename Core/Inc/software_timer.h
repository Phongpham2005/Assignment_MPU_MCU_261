/*
 * software_timer.h - Cac bo dem thoi gian cho may trang thai
 */
#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#define TIMER_CYCLE   10   /* chu ky goi timer_run (ms) = 1 tick cua scheduler */
#define NUM_TIMERS    3

extern int timer_flag[NUM_TIMERS];        /* = 1 khi timer het han */

void setTimer(int index, int duration);   /* duration tinh bang ms */
void timer_run(void);                     /* task chu ky 10 ms     */

#endif /* INC_SOFTWARE_TIMER_H_ */
