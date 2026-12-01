/*
 * traffic_light.h - Dieu khien 2 module den giao thong (moi module 2 chan tin hieu)
 */
#ifndef INC_TRAFFIC_LIGHT_H_
#define INC_TRAFFIC_LIGHT_H_

/* Mau den */
#define LIGHT_OFF   0
#define RED         1
#define AMBER       2
#define GREEN       3

void traffic_init(void);                 /* tat ca 2 tuyen */
void traffic_set(int road, int color);   /* road = 1 hoac 2 */

#endif /* INC_TRAFFIC_LIGHT_H_ */
