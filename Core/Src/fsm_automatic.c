/*
 * fsm_automatic.c
 *
 * Automatic 2-road alternating traffic light FSM.
 * Strictly hardware-independent: interacts only via traffic_light,
 * software_timer, global, and button interfaces.
 */

#include "fsm_automatic.h"
#include "global.h"
#include "software_timer.h"
#include "traffic_light.h"

static void fsm_auto_enter_state(SystemStatus_t next_state,
                                 TrafficColor_t road1_color,
                                 TrafficColor_t road2_color,
                                 uint8_t duration_s) {
    g_status = next_state;
    traffic_set_both(road1_color, road2_color);
    timer_set(TIMER_TRAFFIC, (uint32_t)duration_s * 1000U);
}

void fsm_automatic_init(void) {
    g_status = AUTO_INIT;
}

void fsm_automatic_run(void) {
    switch (g_status) {
        case AUTO_INIT:
            fsm_auto_enter_state(AUTO_RED1_GREEN2, TRAFFIC_RED, TRAFFIC_GREEN, g_time_green_s);
            break;

        case AUTO_RED1_GREEN2:
            if (timer_is_expired(TIMER_TRAFFIC)) {
                fsm_auto_enter_state(AUTO_RED1_AMBER2, TRAFFIC_RED, TRAFFIC_AMBER, g_time_amber_s);
            }
            break;

        case AUTO_RED1_AMBER2:
            if (timer_is_expired(TIMER_TRAFFIC)) {
                fsm_auto_enter_state(AUTO_GREEN1_RED2, TRAFFIC_GREEN, TRAFFIC_RED, g_time_green_s);
            }
            break;

        case AUTO_GREEN1_RED2:
            if (timer_is_expired(TIMER_TRAFFIC)) {
                fsm_auto_enter_state(AUTO_AMBER1_RED2, TRAFFIC_AMBER, TRAFFIC_RED, g_time_amber_s);
            }
            break;

        case AUTO_AMBER1_RED2:
            if (timer_is_expired(TIMER_TRAFFIC)) {
                fsm_auto_enter_state(AUTO_RED1_GREEN2, TRAFFIC_RED, TRAFFIC_GREEN, g_time_green_s);
            }
            break;

        default:
            break;
    }
}
