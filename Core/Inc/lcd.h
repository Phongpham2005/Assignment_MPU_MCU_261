/*
 * lcd.h - LCD 16x2 qua I2C (mach PCF8574)
 *
 * Cac ham lcd_goto / lcd_print_* chi ghi vao bo dem trong RAM (rat nhanh).
 * Task lcd_update moi gui dan cac ky tu thay doi ra LCD, moi lan toi da vai ky tu,
 * de khong task nao chiem CPU lau.
 */
#ifndef INC_LCD_H_
#define INC_LCD_H_

#include <stdint.h>

#define LCD_ROWS   2
#define LCD_COLS   16

void    lcd_init(void);                       /* tu do dia chi I2C va khoi tao LCD */
void    lcd_clear(void);
void    lcd_goto(int row, int col);           /* dat con tro (row 0-1, col 0-15)   */
void    lcd_print_char(char c);
void    lcd_print_str(const char *str);
void    lcd_print_num(int value, int width);  /* in so, them so 0 o dau cho du width chu so */
void    lcd_update(void);                     /* task chu ky 10 ms                 */
uint8_t lcd_get_address(void);                /* dia chi 7 bit tim duoc, 0 = khong thay LCD */

#endif /* INC_LCD_H_ */
