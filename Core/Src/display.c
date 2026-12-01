/*
 * display.c
 *
 * AUTO   : "AUTO 1:R05 2:G03"      MANUAL : "MAN  1:RED 2:GRN"
 *          "T:28.5C  H:65.2%"               "T:28.5C  H:65.2%"
 * TUNING : "TUNE: RED       "  (hoac thong bao SAVED / ERR)
 *          "R>05 G:03 Y:02  "  (dau > chi gia tri dang chinh)
 */
#include "display.h"
#include "global.h"
#include "lcd.h"
#include "dht20.h"
#include "traffic_light.h"

static char color_letter(int color) {
    if (color == RED)   return 'R';
    if (color == GREEN) return 'G';
    if (color == AMBER) return 'Y';
    return '-';
}

static const char *color_name(int color) {
    if (color == RED)   return "RED";
    if (color == GREEN) return "GRN";
    if (color == AMBER) return "YEL";
    return "OFF";
}

/* Dong 2: nhiet do va do am tu DHT20 */
static void display_environment(void) {
    int t = dht20_get_temperature();
    int h = dht20_get_humidity();

    if (t < 0)   t = 0;
    if (t > 999) t = 999;
    if (h < 0)   h = 0;
    if (h > 999) h = 999;

    lcd_goto(1, 0);
    lcd_print_str("T:");
    lcd_print_num(t / 10, 2);
    lcd_print_char('.');
    lcd_print_num(t % 10, 1);
    lcd_print_str("C  H:");
    lcd_print_num(h / 10, 2);
    lcd_print_char('.');
    lcd_print_num(h % 10, 1);
    lcd_print_char('%');
}

void display_auto(int color1, int count1, int color2, int count2) {
    lcd_goto(0, 0);
    lcd_print_str("AUTO 1:");
    lcd_print_char(color_letter(color1));
    lcd_print_num(count1, 2);
    lcd_print_str(" 2:");
    lcd_print_char(color_letter(color2));
    lcd_print_num(count2, 2);
    display_environment();
}

void display_manual(int color1, int color2) {
    lcd_goto(0, 0);
    lcd_print_str("MAN  1:");
    lcd_print_str(color_name(color1));
    lcd_print_str(" 2:");
    lcd_print_str(color_name(color2));
    display_environment();
}

void display_tuning(int selected, int red, int green, int amber, int message) {
    lcd_goto(0, 0);
    if (message == MSG_SAVED)        lcd_print_str("SAVED           ");
    else if (message == MSG_INVALID) lcd_print_str("ERR: R != G + Y ");
    else if (selected == TUNE_RED)   lcd_print_str("TUNE: RED       ");
    else if (selected == TUNE_GREEN) lcd_print_str("TUNE: GREEN     ");
    else                             lcd_print_str("TUNE: AMBER     ");

    lcd_goto(1, 0);
    lcd_print_char('R');
    lcd_print_char(selected == TUNE_RED ? '>' : ':');
    lcd_print_num(red, 2);
    lcd_print_str(" G");
    lcd_print_char(selected == TUNE_GREEN ? '>' : ':');
    lcd_print_num(green, 2);
    lcd_print_str(" Y");
    lcd_print_char(selected == TUNE_AMBER ? '>' : ':');
    lcd_print_num(amber, 2);
    lcd_print_str("  ");
}
