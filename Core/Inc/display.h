/*
 * display.h - Bo cuc man hinh LCD cho tung che do (chi dung cac ham cua module lcd)
 */
#ifndef INC_DISPLAY_H_
#define INC_DISPLAY_H_

/* Thong bao o che do chinh thoi gian */
#define MSG_NONE      0
#define MSG_SAVED     1
#define MSG_INVALID   2

void display_auto(int color1, int count1, int color2, int count2);
void display_manual(int color1, int color2);
void display_tuning(int selected, int red, int green, int amber, int message);

#endif /* INC_DISPLAY_H_ */
