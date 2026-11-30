/*
 * global.c
 *
 * Storage and validation helpers for shared traffic system state.
 */

#include "global.h"
#include "button.h"

SystemStatus_t g_status = AUTO_INIT;

uint8_t g_time_red_s   = DEFAULT_TIME_RED_S;
uint8_t g_time_green_s = DEFAULT_TIME_GREEN_S;
uint8_t g_time_amber_s = DEFAULT_TIME_AMBER_S;

uint8_t g_countdown_road1_s = DEFAULT_TIME_RED_S;
uint8_t g_countdown_road2_s = DEFAULT_TIME_GREEN_S;

void global_init(void) {
    g_status            = AUTO_INIT;
    g_time_red_s        = DEFAULT_TIME_RED_S;
    g_time_green_s      = DEFAULT_TIME_GREEN_S;
    g_time_amber_s      = DEFAULT_TIME_AMBER_S;
    g_countdown_road1_s = g_time_red_s;
    g_countdown_road2_s = g_time_green_s;
}

uint8_t global_validate_timings(uint8_t red_s, uint8_t green_s, uint8_t amber_s) {
    if (red_s < MIN_TIME_LIGHT_S || red_s > MAX_TIME_LIGHT_S) {
        return 0U;
    }
    if (green_s < MIN_TIME_LIGHT_S || green_s > MAX_TIME_LIGHT_S) {
        return 0U;
    }
    if (amber_s < MIN_TIME_LIGHT_S || amber_s > MAX_TIME_LIGHT_S) {
        return 0U;
    }
    if ((uint16_t)red_s != (uint16_t)green_s + (uint16_t)amber_s) {
        return 0U;
    }
    return 1U;
}

uint8_t global_set_timings(uint8_t red_s, uint8_t green_s, uint8_t amber_s) {
    if (!global_validate_timings(red_s, green_s, amber_s)) {
        return 0U;
    }

    g_time_red_s   = red_s;
    g_time_green_s = green_s;
    g_time_amber_s = amber_s;
    return 1U;
}

/*
 * Weak fallbacks so the firmware builds cleanly before Member 2 merges button.c.
 * Once Core/Src/button.c defines these functions, the linker overrides them automatically.
 */
__attribute__((weak)) void button_init(void) {
}

__attribute__((weak)) void button_read(void) {
}

__attribute__((weak)) uint8_t button_is_pressed(uint8_t index) {
    (void)index;
    return 0U;
}

__attribute__((weak)) uint8_t button_is_long_pressed(uint8_t index) {
    (void)index;
    return 0U;
}
