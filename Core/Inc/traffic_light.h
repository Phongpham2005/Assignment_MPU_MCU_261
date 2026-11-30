/*
 * traffic_light.h
 *
 * Hardware abstraction driver for two 2-bit traffic light modules
 * connected to D3-D4 (PB3/PB5) and D5-D6 (PB4/PB10) on XNUCLEO-F103RB.
 */

#ifndef INC_TRAFFIC_LIGHT_H_
#define INC_TRAFFIC_LIGHT_H_

#include <stdint.h>

/*
 * 2-bit signal encoding (bit 1 = Pin A, bit 0 = Pin B).
 * Update these 4 macros after verifying the real color mapping in Step 3.2.
 */
#define TL_CODE_OFF    0x00U  /* A = 0, B = 0 */
#define TL_CODE_GREEN  0x01U  /* A = 0, B = 1 */
#define TL_CODE_AMBER  0x02U  /* A = 1, B = 0 */
#define TL_CODE_RED    0x03U  /* A = 1, B = 1 */

typedef enum {
    TRAFFIC_OFF   = 0U,
    TRAFFIC_GREEN = 1U,
    TRAFFIC_AMBER = 2U,
    TRAFFIC_RED   = 3U
} TrafficColor_t;

typedef enum {
    ROAD_1 = 1U,
    ROAD_2 = 2U
} TrafficRoad_t;

void           traffic_init(void);
void           traffic_set(TrafficRoad_t road, TrafficColor_t color);
void           traffic_set_both(TrafficColor_t road1_color, TrafficColor_t road2_color);
TrafficColor_t traffic_get(TrafficRoad_t road);

/* Step 3.2 hardware verification: cycles raw codes 00 -> 01 -> 10 -> 11 */
void           traffic_light_test_step(void);
uint8_t        traffic_light_get_test_code(void);

#endif /* INC_TRAFFIC_LIGHT_H_ */
