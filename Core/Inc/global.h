/*
 * global.h
 *
 * Shared system states, traffic timing parameters, and countdown counters
 * used across fsm_automatic, fsm_manual, fsm_tuning, and display modules.
 */

#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include <stdint.h>

/* Default traffic light durations in seconds (constraint: RED = GREEN + AMBER) */
#define DEFAULT_TIME_RED_S   5U
#define DEFAULT_TIME_GREEN_S 3U
#define DEFAULT_TIME_AMBER_S 2U

#define MIN_TIME_LIGHT_S     1U
#define MAX_TIME_LIGHT_S     99U

typedef enum {
    /* Automatic Mode */
    AUTO_INIT = 0U,
    AUTO_RED1_GREEN2,
    AUTO_RED1_AMBER2,
    AUTO_GREEN1_RED2,
    AUTO_AMBER1_RED2,

    /* Manual Mode */
    MAN_INIT,
    MAN_RED1_GREEN2,
    MAN_RED1_AMBER2,
    MAN_GREEN1_RED2,
    MAN_AMBER1_RED2,

    /* Tuning Mode */
    TUNE_INIT,
    TUNE_RED,
    TUNE_AMBER,
    TUNE_GREEN
} SystemStatus_t;

extern SystemStatus_t g_status;

extern uint8_t g_time_red_s;
extern uint8_t g_time_green_s;
extern uint8_t g_time_amber_s;

extern uint8_t g_countdown_road1_s;
extern uint8_t g_countdown_road2_s;

void    global_init(void);
uint8_t global_validate_timings(uint8_t red_s, uint8_t green_s, uint8_t amber_s);
uint8_t global_set_timings(uint8_t red_s, uint8_t green_s, uint8_t amber_s);

#endif /* INC_GLOBAL_H_ */
