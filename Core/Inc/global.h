/*
 * global.h - Cac bien va hang so dung chung cho 3 may trang thai
 */
#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

/* ===== Cac gia tri cua bien status ===== */
/* Che do tu dong (fsm_automatic) */
#define AUTO_INIT           0
#define AUTO_RED1_GREEN2    1
#define AUTO_RED1_AMBER2    2
#define AUTO_GREEN1_RED2    3
#define AUTO_AMBER1_RED2    4

/* Che do bang tay (fsm_manual) */
#define MAN_RED1_GREEN2     11
#define MAN_RED1_AMBER2     12
#define MAN_GREEN1_RED2     13
#define MAN_AMBER1_RED2     14

/* Che do chinh thoi gian (fsm_tuning) */
#define TUNE_INIT           20
#define TUNE_RED            21
#define TUNE_GREEN          22
#define TUNE_AMBER          23

/* ===== Software timer dung trong cac may trang thai ===== */
#define TIMER_SECOND        0   /* AUTO: nhip 1 giay de dem nguoc     */
#define TIMER_BLINK         1   /* TUNING: nhay den vang              */
#define TIMER_MESSAGE       2   /* TUNING: thoi gian hien thong bao   */

/* ===== Gioi han thoi gian moi den (giay) ===== */
#define TIME_MIN            1
#define TIME_MAX            99

extern int status;        /* trang thai hien tai cua he thong */

/* Thoi gian moi den (giay). Rang buoc: time_red = time_green + time_amber */
extern int time_red;
extern int time_green;
extern int time_amber;

#endif /* INC_GLOBAL_H_ */
