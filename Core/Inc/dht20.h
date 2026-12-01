/*
 * dht20.h - Cam bien nhiet do, do am DHT20 (I2C, dia chi 0x38)
 *
 * Moi lan do gom 2 buoc de khong phai cho trong task:
 *   dht20_start()  : gui lenh do
 *   dht20_read()   : goi sau do it nhat 80 ms de lay ket qua
 */
#ifndef INC_DHT20_H_
#define INC_DHT20_H_

void dht20_init(void);
void dht20_start(void);
void dht20_read(void);
int  dht20_get_temperature(void);   /* nhiet do x10 (285 = 28.5 do C) */
int  dht20_get_humidity(void);      /* do am x10    (652 = 65.2 %)    */

#endif /* INC_DHT20_H_ */
