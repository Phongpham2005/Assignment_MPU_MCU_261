/*
 * fsm_manual.c - Che do bang tay
 *
 * Moi lan nhan SELECT, den chuyen sang trang thai ke tiep theo dung thu tu cua
 * che do tu dong (Xanh -> Vang -> Do), nen khong the bo qua den Vang.
 * Nhan MODE: sang che do chinh thoi gian.
 */
#include "fsm_manual.h"
#include "global.h"
#include "button.h"
#include "traffic_light.h"
#include "display.h"

void fsm_manual_run(void) {
    switch (status) {
    case MAN_RED1_GREEN2:
        traffic_set(1, RED);
        traffic_set(2, GREEN);
        display_manual(RED, GREEN);
        if (isButtonPressed(BTN_SELECT)) status = MAN_RED1_AMBER2;
        if (isButtonPressed(BTN_MODE))   status = TUNE_INIT;
        break;

    case MAN_RED1_AMBER2:
        traffic_set(1, RED);
        traffic_set(2, AMBER);
        display_manual(RED, AMBER);
        if (isButtonPressed(BTN_SELECT)) status = MAN_GREEN1_RED2;
        if (isButtonPressed(BTN_MODE))   status = TUNE_INIT;
        break;

    case MAN_GREEN1_RED2:
        traffic_set(1, GREEN);
        traffic_set(2, RED);
        display_manual(GREEN, RED);
        if (isButtonPressed(BTN_SELECT)) status = MAN_AMBER1_RED2;
        if (isButtonPressed(BTN_MODE))   status = TUNE_INIT;
        break;

    case MAN_AMBER1_RED2:
        traffic_set(1, AMBER);
        traffic_set(2, RED);
        display_manual(AMBER, RED);
        if (isButtonPressed(BTN_SELECT)) status = MAN_RED1_GREEN2;
        if (isButtonPressed(BTN_MODE))   status = TUNE_INIT;
        break;

    default:
        break;
    }
}
