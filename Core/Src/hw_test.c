/*
 * hw_test.c - Kiem thu phan cung (Buoc 3 cua de bai). Bat bang "#define HW_TEST 1" trong main.c.
 *
 * LCD dong 1: "I2C: 27 38"        -> dia chi cac thiet bi I2C tim thay (hex)
 * LCD dong 2: "A=0 B=1 BTN:1111"  -> to hop dang xuat ra 2 module den (doi moi 3 giay)
 *                                    va muc logic dang doc duoc cua 4 nut D7 D8 D9 D10
 * LED PA5 nhay lien tuc de biet chuong trinh dang chay.
 * Neu LCD khong hien: xem mang hw_test_i2c_found bang Debug (Live Expressions).
 */
#include "main.h"
#include "hw_test.h"
#include "lcd.h"

extern I2C_HandleTypeDef hi2c1;

uint8_t hw_test_i2c_found[4];   /* dia chi 7 bit cua cac thiet bi I2C tim thay */
int     hw_test_i2c_count = 0;

static char hex_digit(uint8_t value) {
    return (value < 10) ? ('0' + value) : ('A' + value - 10);
}

static void lcd_flush(void) {   /* day toan bo bo dem ra LCD */
    for (int i = 0; i < LCD_ROWS * LCD_COLS; i++) lcd_update();
}

void hw_test_run(void) {
    /* 3.4 Quet thiet bi I2C */
    for (uint8_t addr = 1; addr < 128; addr++) {
        if (HAL_I2C_IsDeviceReady(&hi2c1, addr << 1, 1, 10) == HAL_OK) {
            if (hw_test_i2c_count < 4) hw_test_i2c_found[hw_test_i2c_count++] = addr;
        }
    }
    lcd_goto(0, 0);
    lcd_print_str("I2C:");
    for (int i = 0; i < hw_test_i2c_count; i++) {
        lcd_print_char(' ');
        lcd_print_char(hex_digit(hw_test_i2c_found[i] >> 4));
        lcd_print_char(hex_digit(hw_test_i2c_found[i] & 0x0F));
    }

    while (1) {
        for (int i = 0; i < 4; i++) {
            GPIO_PinState a = ((i >> 1) & 1) ? GPIO_PIN_SET : GPIO_PIN_RESET;
            GPIO_PinState b = (i & 1) ? GPIO_PIN_SET : GPIO_PIN_RESET;

            /* 3.2 Xuat to hop (A, B) ra ca 2 module den */
            HAL_GPIO_WritePin(TL1_A_GPIO_Port, TL1_A_Pin, a);
            HAL_GPIO_WritePin(TL1_B_GPIO_Port, TL1_B_Pin, b);
            HAL_GPIO_WritePin(TL2_A_GPIO_Port, TL2_A_Pin, a);
            HAL_GPIO_WritePin(TL2_B_GPIO_Port, TL2_B_Pin, b);

            for (int k = 0; k < 30; k++) {              /* giu 3 giay */
                lcd_goto(1, 0);
                lcd_print_str("A=");
                lcd_print_num(a, 1);
                lcd_print_str(" B=");
                lcd_print_num(b, 1);
                lcd_print_str(" BTN:");
                /* 3.3 Muc logic cua 4 nut */
                lcd_print_num(HAL_GPIO_ReadPin(BTN_1_GPIO_Port, BTN_1_Pin), 1);
                lcd_print_num(HAL_GPIO_ReadPin(BTN_2_GPIO_Port, BTN_2_Pin), 1);
                lcd_print_num(HAL_GPIO_ReadPin(BTN_3_GPIO_Port, BTN_3_Pin), 1);
                lcd_print_num(HAL_GPIO_ReadPin(BTN_4_GPIO_Port, BTN_4_Pin), 1);
                lcd_flush();

                HAL_GPIO_TogglePin(LD2_GPIO_Port, LD2_Pin);   /* 3.1 LED PA5 nhay */
                HAL_Delay(100);
            }
        }
    }
}
