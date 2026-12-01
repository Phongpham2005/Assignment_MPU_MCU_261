/*
 * traffic_light.c
 */
#include "main.h"
#include "traffic_light.h"

/*
 * Bang to hop tin hieu {A, B} cho tung mau, chi so la LIGHT_OFF, RED, AMBER, GREEN.
 * >>> PHAI kiem tra lai bang HW_TEST tren mach that (muc 3.2 cua de) va sua cho dung. <<<
 */
static const uint8_t signal_table[4][2] = {
    /* LIGHT_OFF */ {0, 0},
    /* RED       */ {1, 1},
    /* AMBER     */ {0, 1},
    /* GREEN     */ {1, 0},
};

static int current_color[2] = { -1, -1 };   /* mau dang hien thi o tuyen 1, tuyen 2 */

void traffic_init(void) {
    current_color[0] = -1;
    current_color[1] = -1;
    traffic_set(1, LIGHT_OFF);
    traffic_set(2, LIGHT_OFF);
}

void traffic_set(int road, int color) {
    int me    = road - 1;
    int other = 1 - me;

    /* An toan: neu tuyen kia dang XANH thi tuyen nay khong duoc XANH -> ep ve DO */
    if (color == GREEN && current_color[other] == GREEN) color = RED;

    if (current_color[me] == color) return;   /* khong doi thi khong ghi lai chan */
    current_color[me] = color;

    if (road == 1) {
        HAL_GPIO_WritePin(TL1_A_GPIO_Port, TL1_A_Pin, signal_table[color][0] ? GPIO_PIN_SET : GPIO_PIN_RESET);
        HAL_GPIO_WritePin(TL1_B_GPIO_Port, TL1_B_Pin, signal_table[color][1] ? GPIO_PIN_SET : GPIO_PIN_RESET);
    } else {
        HAL_GPIO_WritePin(TL2_A_GPIO_Port, TL2_A_Pin, signal_table[color][0] ? GPIO_PIN_SET : GPIO_PIN_RESET);
        HAL_GPIO_WritePin(TL2_B_GPIO_Port, TL2_B_Pin, signal_table[color][1] ? GPIO_PIN_SET : GPIO_PIN_RESET);
    }
}
