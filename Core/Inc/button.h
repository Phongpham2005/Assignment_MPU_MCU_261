/*
 * button.h - Doc 4 nut nhan, chong doi, phat hien nhan va nhan giu
 */
#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#define NUM_BUTTONS   4

/* Chi so nut (thu tu theo chan D7, D8, D9, D10) */
#define BTN_MODE      0   /* D7 : doi che do                                   */
#define BTN_SELECT    1   /* D8 : MANUAL: trang thai den ke tiep / TUNING: xac nhan */
#define BTN_UP        2   /* D9 : TUNING: tang                                  */
#define BTN_DOWN      3   /* D10: TUNING: giam                                  */

/* Muc logic doc duoc khi nut DANG NHAN (xac dinh bang HW_TEST, muc 3.3 cua de) */
#define BUTTON_PRESSED_LEVEL   GPIO_PIN_RESET

void button_reading(void);            /* task chu ky 10 ms */
int  isButtonPressed(int index);      /* tra ve 1 dung MOT lan cho moi lan nhan */
int  isButtonLongPressed(int index);  /* giu qua 1 s: tra ve 1 moi 200 ms       */
void button_clear(void);              /* xoa moi su kien nut con sot            */

#endif /* INC_BUTTON_H_ */
