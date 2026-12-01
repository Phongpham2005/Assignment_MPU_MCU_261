/*
 * fsm_tuning.c - Che do chinh thoi gian
 *
 * Lan luot chinh DO -> XANH -> VANG tren ban nhap (tune_red, tune_green, tune_amber):
 *   UP / DOWN : tang / giam 1 giay trong khoang TIME_MIN..TIME_MAX (giu nut de chay nhanh)
 *   SELECT    : xac nhan gia tri dang chinh va sang den ke tiep
 *   MODE      : thoat ve che do tu dong (gia tri chua luu bi bo)
 * Sau khi xac nhan den VANG, he thong kiem tra rang buoc  DO = XANH + VANG:
 *   - dung : luu vao time_red, time_green, time_amber va bao SAVED
 *   - sai  : KHONG luu, bao loi, giu nguyen thoi gian cu
 * Trong che do nay ca 2 tuyen nhay den VANG (canh bao), khong tuyen nao Xanh.
 */
#include "fsm_tuning.h"
#include "global.h"
#include "software_timer.h"
#include "button.h"
#include "traffic_light.h"
#include "display.h"

static int tune_red, tune_green, tune_amber;   /* ban nhap dang chinh */
static int message  = MSG_NONE;
static int blink_on = 0;

/* Phan chung cua 3 trang thai chinh: nhay den vang, tat thong bao, ve man hinh */
static void tuning_common(void) {
    if (timer_flag[TIMER_BLINK]) {
        setTimer(TIMER_BLINK, 500);
        blink_on = !blink_on;
    }
    traffic_set(1, blink_on ? AMBER : LIGHT_OFF);
    traffic_set(2, blink_on ? AMBER : LIGHT_OFF);

    if (message != MSG_NONE && timer_flag[TIMER_MESSAGE]) message = MSG_NONE;

    display_tuning(status, tune_red, tune_green, tune_amber, message);
}

/* Tang / giam gia tri theo nut UP / DOWN, quay vong trong TIME_MIN..TIME_MAX */
static int adjust(int value) {
    if (isButtonPressed(BTN_UP) || isButtonLongPressed(BTN_UP)) {
        value = (value >= TIME_MAX) ? TIME_MIN : value + 1;
    }
    if (isButtonPressed(BTN_DOWN) || isButtonLongPressed(BTN_DOWN)) {
        value = (value <= TIME_MIN) ? TIME_MAX : value - 1;
    }
    return value;
}

void fsm_tuning_run(void) {
    switch (status) {
    case TUNE_INIT:
        tune_red   = time_red;
        tune_green = time_green;
        tune_amber = time_amber;
        message    = MSG_NONE;
        blink_on   = 1;
        setTimer(TIMER_BLINK, 500);
        button_clear();
        status = TUNE_RED;
        break;

    case TUNE_RED:
        tuning_common();
        tune_red = adjust(tune_red);
        if (isButtonPressed(BTN_SELECT)) status = TUNE_GREEN;
        if (isButtonPressed(BTN_MODE))   status = AUTO_INIT;
        break;

    case TUNE_GREEN:
        tuning_common();
        tune_green = adjust(tune_green);
        if (isButtonPressed(BTN_SELECT)) status = TUNE_AMBER;
        if (isButtonPressed(BTN_MODE))   status = AUTO_INIT;
        break;

    case TUNE_AMBER:
        tuning_common();
        tune_amber = adjust(tune_amber);
        if (isButtonPressed(BTN_SELECT)) {
            if (tune_red == tune_green + tune_amber) {   /* hop le -> luu */
                time_red   = tune_red;
                time_green = tune_green;
                time_amber = tune_amber;
                message = MSG_SAVED;
            } else {                                     /* khong hop le -> khong luu */
                message = MSG_INVALID;
            }
            setTimer(TIMER_MESSAGE, 2000);
            status = TUNE_RED;
        }
        if (isButtonPressed(BTN_MODE)) status = AUTO_INIT;
        break;

    default:
        break;
    }
}
