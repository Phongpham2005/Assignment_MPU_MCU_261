/*
 * traffic_light.c
 *
 * 2-bit GPIO driver for both traffic light modules.
 * Hardware pin labels from MPU_MCU_Assign.ioc:
 *   Road 1 (D3-D4): TL1_A (PB3), TL1_B (PB5)
 *   Road 2 (D5-D6): TL2_A (PB4), TL2_B (PB10)
 */

#include "traffic_light.h"

#ifndef UNIT_TEST
#include "main.h"
#else
/* Optional host unit-test hook to observe raw (A, B) output bits */
__attribute__((weak)) void traffic_test_gpio_hook(TrafficRoad_t road, uint8_t bit_a, uint8_t bit_b) {
    (void)road;
    (void)bit_a;
    (void)bit_b;
}
#endif

static TrafficColor_t road_color[2] = {TRAFFIC_OFF, TRAFFIC_OFF};
static uint8_t        hw_test_code  = 0U;

static uint8_t traffic_color_to_code(TrafficColor_t color) {
    switch (color) {
        case TRAFFIC_GREEN: return TL_CODE_GREEN;
        case TRAFFIC_AMBER: return TL_CODE_AMBER;
        case TRAFFIC_RED:   return TL_CODE_RED;
        case TRAFFIC_OFF:
        default:            return TL_CODE_OFF;
    }
}

static void traffic_write_raw_code(TrafficRoad_t road, uint8_t code) {
    uint8_t bit_a = (code >> 1U) & 0x01U;
    uint8_t bit_b = code & 0x01U;

#ifndef UNIT_TEST
    GPIO_PinState pin_a = bit_a ? GPIO_PIN_SET : GPIO_PIN_RESET;
    GPIO_PinState pin_b = bit_b ? GPIO_PIN_SET : GPIO_PIN_RESET;

    if (road == ROAD_1) {
        HAL_GPIO_WritePin(TL1_A_GPIO_Port, TL1_A_Pin, pin_a);
        HAL_GPIO_WritePin(TL1_B_GPIO_Port, TL1_B_Pin, pin_b);
    } else if (road == ROAD_2) {
        HAL_GPIO_WritePin(TL2_A_GPIO_Port, TL2_A_Pin, pin_a);
        HAL_GPIO_WritePin(TL2_B_GPIO_Port, TL2_B_Pin, pin_b);
    }
#else
    traffic_test_gpio_hook(road, bit_a, bit_b);
#endif
}

void traffic_init(void) {
    traffic_set(ROAD_1, TRAFFIC_OFF);
    traffic_set(ROAD_2, TRAFFIC_OFF);
}

void traffic_set(TrafficRoad_t road, TrafficColor_t color) {
    if (road != ROAD_1 && road != ROAD_2) {
        return;
    }

    uint8_t idx = (road == ROAD_1) ? 0U : 1U;
    road_color[idx] = color;
    traffic_write_raw_code(road, traffic_color_to_code(color));
}

void traffic_set_both(TrafficColor_t road1_color, TrafficColor_t road2_color) {
    /* Hardware safety interlock: never allow both roads to show GREEN simultaneously */
    if (road1_color == TRAFFIC_GREEN && road2_color == TRAFFIC_GREEN) {
        traffic_set(ROAD_1, TRAFFIC_RED);
        traffic_set(ROAD_2, TRAFFIC_RED);
        return;
    }

    traffic_set(ROAD_1, road1_color);
    traffic_set(ROAD_2, road2_color);
}

TrafficColor_t traffic_get(TrafficRoad_t road) {
    if (road == ROAD_1) {
        return road_color[0];
    }
    if (road == ROAD_2) {
        return road_color[1];
    }
    return TRAFFIC_OFF;
}

void traffic_light_test_step(void) {
    traffic_write_raw_code(ROAD_1, hw_test_code);
    traffic_write_raw_code(ROAD_2, hw_test_code);
    hw_test_code = (hw_test_code + 1U) & 0x03U;
}

uint8_t traffic_light_get_test_code(void) {
    return (hw_test_code + 3U) & 0x03U;
}
