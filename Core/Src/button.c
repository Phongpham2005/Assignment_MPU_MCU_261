/*
 * button.c
 */
#include "main.h"
#include "button.h"

#define LONG_PRESS_TICKS   100   /* 1 s   : bat dau tinh la nhan giu      */
#define REPEAT_TICKS       20    /* 200 ms: chu ky lap lai khi dang giu   */

#define RELEASED_LEVEL  ((BUTTON_PRESSED_LEVEL == GPIO_PIN_RESET) ? GPIO_PIN_SET : GPIO_PIN_RESET)

static GPIO_TypeDef *const button_port[NUM_BUTTONS] = {
    BTN_1_GPIO_Port, BTN_2_GPIO_Port, BTN_3_GPIO_Port, BTN_4_GPIO_Port };
static const uint16_t button_pin[NUM_BUTTONS] = {
    BTN_1_Pin, BTN_2_Pin, BTN_3_Pin, BTN_4_Pin };

/* 3 lan doc gan nhat cua moi nut de chong doi */
static GPIO_PinState key_reg0[NUM_BUTTONS] = { RELEASED_LEVEL, RELEASED_LEVEL, RELEASED_LEVEL, RELEASED_LEVEL };
static GPIO_PinState key_reg1[NUM_BUTTONS] = { RELEASED_LEVEL, RELEASED_LEVEL, RELEASED_LEVEL, RELEASED_LEVEL };
static GPIO_PinState key_reg2[NUM_BUTTONS] = { RELEASED_LEVEL, RELEASED_LEVEL, RELEASED_LEVEL, RELEASED_LEVEL };
static GPIO_PinState stable[NUM_BUTTONS]   = { RELEASED_LEVEL, RELEASED_LEVEL, RELEASED_LEVEL, RELEASED_LEVEL };

static int hold_counter[NUM_BUTTONS];
static int press_flag[NUM_BUTTONS];
static int long_flag[NUM_BUTTONS];

void button_reading(void) {
    for (int i = 0; i < NUM_BUTTONS; i++) {
        key_reg2[i] = key_reg1[i];
        key_reg1[i] = key_reg0[i];
        key_reg0[i] = HAL_GPIO_ReadPin(button_port[i], button_pin[i]);

        /* Chi tin khi 3 lan doc lien tiep (30 ms) giong nhau */
        if (key_reg0[i] != key_reg1[i] || key_reg1[i] != key_reg2[i]) continue;

        if (key_reg2[i] != stable[i]) {                 /* vua doi trang thai */
            stable[i] = key_reg2[i];
            if (stable[i] == BUTTON_PRESSED_LEVEL) {
                press_flag[i]   = 1;                    /* mot lan nhan */
                hold_counter[i] = LONG_PRESS_TICKS;
            }
        } else if (stable[i] == BUTTON_PRESSED_LEVEL) { /* dang giu nut */
            hold_counter[i]--;
            if (hold_counter[i] <= 0) {
                long_flag[i]    = 1;
                hold_counter[i] = REPEAT_TICKS;
            }
        }
    }
}

int isButtonPressed(int index) {
    if (press_flag[index]) {
        press_flag[index] = 0;
        return 1;
    }
    return 0;
}

int isButtonLongPressed(int index) {
    if (long_flag[index]) {
        long_flag[index] = 0;
        return 1;
    }
    return 0;
}

void button_clear(void) {
    for (int i = 0; i < NUM_BUTTONS; i++) {
        press_flag[i] = 0;
        long_flag[i]  = 0;
    }
}
