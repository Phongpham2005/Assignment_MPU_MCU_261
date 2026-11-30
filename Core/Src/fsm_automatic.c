/*
 * fsm_automatic.c
 *
 * Automatic 2-road alternating traffic light FSM with 1-second countdown
 * tracking and safe mode transition to Manual mode.
 * Strictly hardware-independent: zero HAL_* calls.
 */

#include "fsm_automatic.h"
#include "button.h"
#include "global.h"
#include "software_timer.h"
#include "traffic_light.h"

#define ONE_SECOND_MS 1000U

static void fsm_auto_enter_state(SystemStatus_t next_state,
                                 TrafficColor_t road1_color,
                                 TrafficColor_t road2_color,
                                 uint8_t duration_s,
                                 uint8_t road1_countdown_s,
                                 uint8_t road2_countdown_s) {
    g_status            = next_state;
    g_countdown_road1_s = road1_countdown_s;
    g_countdown_road2_s = road2_countdown_s;

    traffic_set_both(road1_color, road2_color);
    timer_set(TIMER_TRAFFIC, (uint32_t)duration_s * ONE_SECOND_MS);
    timer_set(TIMER_COUNTDOWN, ONE_SECOND_MS);
}

static void fsm_auto_update_countdown(void) {
    if (timer_is_expired(TIMER_COUNTDOWN)) {
        if (g_countdown_road1_s > 0U) {
            g_countdown_road1_s--;
        }
        if (g_countdown_road2_s > 0U) {
            g_countdown_road2_s--;
        }
        timer_set(TIMER_COUNTDOWN, ONE_SECOND_MS);
    }
}

static uint8_t fsm_auto_check_mode_switch(void) {
    if (button_is_pressed(BTN_MODE)) {
        timer_clear(TIMER_TRAFFIC);
        timer_clear(TIMER_COUNTDOWN);
        g_status = MAN_INIT;
        return 1U;
    }
    return 0U;
}

void fsm_automatic_init(void) {
    timer_clear(TIMER_TRAFFIC);
    timer_clear(TIMER_COUNTDOWN);
    g_status = AUTO_INIT;
}

void fsm_automatic_run(void) {
    switch (g_status) {
        case AUTO_INIT:
            fsm_auto_enter_state(AUTO_RED1_GREEN2,
                                 TRAFFIC_RED, TRAFFIC_GREEN,
                                 g_time_green_s,
                                 g_time_red_s, g_time_green_s);
            break;

        case AUTO_RED1_GREEN2:
            if (fsm_auto_check_mode_switch()) {
                break;
            }
            if (timer_is_expired(TIMER_TRAFFIC)) {
                fsm_auto_enter_state(AUTO_RED1_AMBER2,
                                     TRAFFIC_RED, TRAFFIC_AMBER,
                                     g_time_amber_s,
                                     g_time_amber_s, g_time_amber_s);
            } else {
                fsm_auto_update_countdown();
            }
            break;

        case AUTO_RED1_AMBER2:
            if (fsm_auto_check_mode_switch()) {
                break;
            }
            if (timer_is_expired(TIMER_TRAFFIC)) {
                fsm_auto_enter_state(AUTO_GREEN1_RED2,
                                     TRAFFIC_GREEN, TRAFFIC_RED,
                                     g_time_green_s,
                                     g_time_green_s, g_time_red_s);
            } else {
                fsm_auto_update_countdown();
            }
            break;

        case AUTO_GREEN1_RED2:
            if (fsm_auto_check_mode_switch()) {
                break;
            }
            if (timer_is_expired(TIMER_TRAFFIC)) {
                fsm_auto_enter_state(AUTO_AMBER1_RED2,
                                     TRAFFIC_AMBER, TRAFFIC_RED,
                                     g_time_amber_s,
                                     g_time_amber_s, g_time_amber_s);
            } else {
                fsm_auto_update_countdown();
            }
            break;

        case AUTO_AMBER1_RED2:
            if (fsm_auto_check_mode_switch()) {
                break;
            }
            if (timer_is_expired(TIMER_TRAFFIC)) {
                fsm_auto_enter_state(AUTO_RED1_GREEN2,
                                     TRAFFIC_RED, TRAFFIC_GREEN,
                                     g_time_green_s,
                                     g_time_red_s, g_time_green_s);
            } else {
                fsm_auto_update_countdown();
            }
            break;

        default:
            break;
    }
}
