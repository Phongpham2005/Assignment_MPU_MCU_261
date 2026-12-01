/*
 * software_timer.c
 */
#include "software_timer.h"

static int timer_counter[NUM_TIMERS];
int timer_flag[NUM_TIMERS];

void setTimer(int index, int duration) {
    timer_counter[index] = duration / TIMER_CYCLE;
    if (timer_counter[index] < 1) timer_counter[index] = 1;
    timer_flag[index] = 0;
}

void timer_run(void) {
    for (int i = 0; i < NUM_TIMERS; i++) {
        if (timer_counter[i] > 0) {
            timer_counter[i]--;
            if (timer_counter[i] == 0) timer_flag[i] = 1;
        }
    }
}
