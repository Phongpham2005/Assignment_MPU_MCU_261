/*
 * lcd.c
 */
#include "main.h"
#include "lcd.h"

extern I2C_HandleTypeDef hi2c1;

/* Cac bit cua PCF8574 noi voi LCD: P0 = RS, P2 = EN, P3 = den nen, P4..P7 = D4..D7 */
#define LCD_RS          0x01
#define LCD_EN          0x04
#define LCD_BACKLIGHT   0x08

#define DHT20_ADDRESS          0x38   /* khong phai LCD, bo qua khi do dia chi */
#define LCD_CHARS_PER_UPDATE   4      /* so ky tu toi da gui trong 1 lan lcd_update */

static uint8_t lcd_address = 0;               /* dia chi 7 bit, 0 = chua tim thay */
static char    buffer[LCD_ROWS][LCD_COLS];    /* noi dung MUON hien thi           */
static char    shown[LCD_ROWS][LCD_COLS];     /* noi dung DANG co tren LCD        */
static int     cur_row = 0, cur_col = 0;

/* Gui 1 byte (lenh khi rs = 0, du lieu khi rs = LCD_RS) theo che do 4 bit */
static void lcd_send(uint8_t value, uint8_t rs) {
    uint8_t high = (value & 0xF0) | LCD_BACKLIGHT | rs;
    uint8_t low  = ((value << 4) & 0xF0) | LCD_BACKLIGHT | rs;
    uint8_t data[4] = { high | LCD_EN, high, low | LCD_EN, low };

    if (lcd_address == 0) return;
    HAL_I2C_Master_Transmit(&hi2c1, lcd_address << 1, data, 4, 10);
}

/* Do bus I2C tim dia chi LCD (PCF8574: 0x20-0x27, PCF8574A: 0x38-0x3F) */
static uint8_t lcd_find_address(void) {
    for (uint8_t addr = 0x20; addr <= 0x3F; addr++) {
        if (addr == DHT20_ADDRESS) continue;
        if (HAL_I2C_IsDeviceReady(&hi2c1, addr << 1, 2, 10) == HAL_OK) return addr;
    }
    return 0;
}

void lcd_init(void) {
    HAL_Delay(50);                 /* cho LCD on dinh sau khi cap nguon */
    lcd_address = lcd_find_address();

    lcd_send(0x33, 0);             /* chuyen sang giao tiep 4 bit */
    lcd_send(0x32, 0);
    HAL_Delay(50);
    lcd_send(0x28, 0);             /* 2 dong, font 5x8 */
    HAL_Delay(50);
    lcd_send(0x01, 0);             /* xoa man hinh */
    HAL_Delay(50);
    lcd_send(0x06, 0);             /* con tro tu dong sang phai */
    HAL_Delay(50);
    lcd_send(0x0C, 0);             /* bat hien thi, tat con tro */
    HAL_Delay(50);

    for (int r = 0; r < LCD_ROWS; r++) {
        for (int c = 0; c < LCD_COLS; c++) {
            buffer[r][c] = ' ';
            shown[r][c]  = ' ';
        }
    }
    cur_row = 0;
    cur_col = 0;
}

uint8_t lcd_get_address(void) {
    return lcd_address;
}

void lcd_clear(void) {
    for (int r = 0; r < LCD_ROWS; r++) {
        for (int c = 0; c < LCD_COLS; c++) buffer[r][c] = ' ';
    }
    cur_row = 0;
    cur_col = 0;
}

void lcd_goto(int row, int col) {
    if (row < 0 || row >= LCD_ROWS || col < 0 || col >= LCD_COLS) return;
    cur_row = row;
    cur_col = col;
}

void lcd_print_char(char c) {
    if (cur_col >= LCD_COLS) return;       /* het dong thi bo qua */
    buffer[cur_row][cur_col++] = c;
}

void lcd_print_str(const char *str) {
    while (*str) lcd_print_char(*str++);
}

void lcd_print_num(int value, int width) {
    char digits[10];

    if (width > 10) width = 10;
    if (value < 0) value = 0;
    for (int i = width - 1; i >= 0; i--) {  /* lay tung chu so tu phai sang trai */
        digits[i] = '0' + (value % 10);
        value /= 10;
    }
    for (int i = 0; i < width; i++) lcd_print_char(digits[i]);
}

/* Tim o dau tien khac voi LCD, dat con tro toi do va gui toi da LCD_CHARS_PER_UPDATE ky tu */
void lcd_update(void) {
    for (int r = 0; r < LCD_ROWS; r++) {
        for (int c = 0; c < LCD_COLS; c++) {
            if (buffer[r][c] == shown[r][c]) continue;

            lcd_send(0x80 | (r * 0x40 + c), 0);             /* dat con tro LCD */
            for (int n = 0; n < LCD_CHARS_PER_UPDATE && c < LCD_COLS; n++, c++) {
                lcd_send((uint8_t)buffer[r][c], LCD_RS);
                shown[r][c] = buffer[r][c];
            }
            return;                                          /* phan con lai de lan sau */
        }
    }
}
