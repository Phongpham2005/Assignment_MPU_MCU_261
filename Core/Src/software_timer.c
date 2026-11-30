/*
 * software_timer.c
 *
 * Multi-channel software timer updated by a 10 ms scheduler task.
 */

#include "software_timer.h"

static uint32_t timer_counter[NUM_TIMERS];
static uint8_t  timer_flag[NUM_TIMERS];

void timer_init(void) {
    for (uint8_t i = 0U; i < NUM_TIMERS; i++) {
        timer_counter[i] = 0U;
        timer_flag[i]    = 0U;
    }
}

void timer_set(uint8_t index, uint32_t duration_ms) {
    if (index >= NUM_TIMERS) {
        return;
    }

    if (duration_ms == 0U) {
        timer_counter[index] = 0U;
        timer_flag[index]    = 1U;
        return;
    }

    uint32_t ticks = duration_ms / TIMER_TICK_MS;
    if (ticks == 0U) {
        ticks = 1U;
    }

    timer_counter[index] = ticks;
    timer_flag[index]    = 0U;
}

void timer_clear(uint8_t index) {
    if (index >= NUM_TIMERS) {
        return;
    }

    timer_counter[index] = 0U;
    timer_flag[index]    = 0U;
}

uint8_t timer_is_expired(uint8_t index) {
    if (index >= NUM_TIMERS) {
        return 0U;
    }

    return timer_flag[index];
}

uint32_t timer_get_remaining_ms(uint8_t index) {
    if (index >= NUM_TIMERS) {
        return 0U;
    }

    return timer_counter[index] * TIMER_TICK_MS;
}

void timer_run(void) {
    for (uint8_t i = 0U; i < NUM_TIMERS; i++) {
        if (timer_counter[i] > 0U) {
            timer_counter[i]--;
            if (timer_counter[i] == 0U) {
                timer_flag[i] = 1U;
            }
        }
    }
}
