/*
 * software_timer.h
 *
 * Multi-channel software timer driven by a 10 ms scheduler tick.
 */

#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#include <stdint.h>
#include "scheduler.h"

#define NUM_TIMERS    6U
#define TIMER_TICK_MS SCH_TICK_MS

/* Logical timer channel assignments shared across FSMs and UI */
typedef enum {
    TIMER_TRAFFIC   = 0U,  /* Main traffic state duration timer */
    TIMER_COUNTDOWN = 1U,  /* 1-second countdown display update timer */
    TIMER_BLINK     = 2U,  /* LED blinking timer (tuning / warning modes) */
    TIMER_DISPLAY   = 3U,  /* LCD refresh cadence timer */
    TIMER_MANUAL    = 4U,  /* Optional timeout/debounce helper for manual mode */
    TIMER_AUX       = 5U   /* General-purpose auxiliary channel */
} TimerChannel_t;

void     timer_init(void);
void     timer_set(uint8_t index, uint32_t duration_ms);
void     timer_clear(uint8_t index);
uint8_t  timer_is_expired(uint8_t index);
uint32_t timer_get_remaining_ms(uint8_t index);
void     timer_run(void);  /* Schedule every 10 ms (period = 1 tick) */

#endif /* INC_SOFTWARE_TIMER_H_ */
