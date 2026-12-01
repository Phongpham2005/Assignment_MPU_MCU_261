/*
 * fsm_automatic.c - Che do tu dong
 *
 * Chu trinh: RED1_GREEN2 -> RED1_AMBER2 -> GREEN1_RED2 -> AMBER1_RED2 -> lap lai.
 * Moi giay giam 2 bo dem; den Xanh/Vang dem ve 0 thi chuyen trang thai.
 * Vi time_red = time_green + time_amber nen den Do cua tuyen kia cung ve 0 dung luc do.
 * Nhan MODE: sang che do bang tay, GIU NGUYEN mau den dang hien thi.
 */
#include "fsm_automatic.h"
#include "global.h"
#include "software_timer.h"
#include "button.h"
#include "traffic_light.h"
#include "display.h"

static int count1 = 0;   /* so giay con lai cua den dang sang o tuyen 1 */
static int count2 = 0;   /* so giay con lai cua den dang sang o tuyen 2 */

/* Tra ve 1 moi khi troi qua 1 giay (va giam 2 bo dem) */
static int one_second_passed(void) {
    if (timer_flag[TIMER_SECOND] == 0) return 0;
    setTimer(TIMER_SECOND, 1000);
    count1--;
    count2--;
    return 1;
}

void fsm_automatic_run(void) {
    switch (status) {
    case AUTO_INIT:
        count1 = time_red;
        count2 = time_green;
        setTimer(TIMER_SECOND, 1000);
        button_clear();
        status = AUTO_RED1_GREEN2;
        break;

    case AUTO_RED1_GREEN2:
        traffic_set(1, RED);
        traffic_set(2, GREEN);
        display_auto(RED, count1, GREEN, count2);
        if (one_second_passed() && count2 <= 0) {
            status = AUTO_RED1_AMBER2;
            count2 = time_amber;
        }
        if (isButtonPressed(BTN_MODE)) {
            button_clear();
            status = MAN_RED1_GREEN2;
        }
        break;

    case AUTO_RED1_AMBER2:
        traffic_set(1, RED);
        traffic_set(2, AMBER);
        display_auto(RED, count1, AMBER, count2);
        if (one_second_passed() && count2 <= 0) {
            status = AUTO_GREEN1_RED2;
            count1 = time_green;
            count2 = time_red;
        }
        if (isButtonPressed(BTN_MODE)) {
            button_clear();
            status = MAN_RED1_AMBER2;
        }
        break;

    case AUTO_GREEN1_RED2:
        traffic_set(1, GREEN);
        traffic_set(2, RED);
        display_auto(GREEN, count1, RED, count2);
        if (one_second_passed() && count1 <= 0) {
            status = AUTO_AMBER1_RED2;
            count1 = time_amber;
        }
        if (isButtonPressed(BTN_MODE)) {
            button_clear();
            status = MAN_GREEN1_RED2;
        }
        break;

    case AUTO_AMBER1_RED2:
        traffic_set(1, AMBER);
        traffic_set(2, RED);
        display_auto(AMBER, count1, RED, count2);
        if (one_second_passed() && count1 <= 0) {
            status = AUTO_RED1_GREEN2;
            count1 = time_red;
            count2 = time_green;
        }
        if (isButtonPressed(BTN_MODE)) {
            button_clear();
            status = MAN_AMBER1_RED2;
        }
        break;

    default:
        break;
    }
}
