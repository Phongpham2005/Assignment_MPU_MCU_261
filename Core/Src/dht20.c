/*
 * dht20.c
 */
#include "main.h"
#include "dht20.h"

extern I2C_HandleTypeDef hi2c1;

#define DHT20_ADDRESS   (0x38 << 1)
#define I2C_TIMEOUT     10

static int temperature_x10 = 0;
static int humidity_x10    = 0;

/* Khoi tao lai 1 thanh ghi cua DHT20 (theo huong dan cua nha san xuat) */
static void dht20_reset_register(uint8_t reg) {
    uint8_t data[3] = { reg, 0x00, 0x00 };
    uint8_t reply[3] = { 0 };

    HAL_I2C_Master_Transmit(&hi2c1, DHT20_ADDRESS, data, 3, I2C_TIMEOUT);
    HAL_Delay(10);
    HAL_I2C_Master_Receive(&hi2c1, DHT20_ADDRESS, reply, 3, I2C_TIMEOUT);
    HAL_Delay(10);
    data[0] = 0xB0 | reg;
    data[1] = reply[1];
    data[2] = reply[2];
    HAL_I2C_Master_Transmit(&hi2c1, DHT20_ADDRESS, data, 3, I2C_TIMEOUT);
    HAL_Delay(10);
}

void dht20_init(void) {
    uint8_t state = 0;

    HAL_Delay(100);                                   /* cam bien can 100 ms sau khi cap nguon */
    HAL_I2C_Master_Receive(&hi2c1, DHT20_ADDRESS, &state, 1, I2C_TIMEOUT);
    if ((state & 0x18) != 0x18) {                     /* chua duoc hieu chinh -> khoi tao lai */
        dht20_reset_register(0x1B);
        dht20_reset_register(0x1C);
        dht20_reset_register(0x1E);
    }
}

void dht20_start(void) {
    uint8_t command[3] = { 0xAC, 0x33, 0x00 };        /* lenh bat dau do */
    HAL_I2C_Master_Transmit(&hi2c1, DHT20_ADDRESS, command, 3, I2C_TIMEOUT);
}

void dht20_read(void) {
    uint8_t  data[7];
    uint32_t raw_humidity, raw_temperature;

    if (HAL_I2C_Master_Receive(&hi2c1, DHT20_ADDRESS, data, 7, I2C_TIMEOUT) != HAL_OK) return;
    if (data[0] & 0x80) return;                       /* cam bien con dang do -> giu gia tri cu */

    /* Do am 20 bit: data[1], data[2], 4 bit cao cua data[3] */
    raw_humidity = ((uint32_t)data[1] << 12) | ((uint32_t)data[2] << 4) | (data[3] >> 4);
    /* Nhiet do 20 bit: 4 bit thap cua data[3], data[4], data[5] */
    raw_temperature = ((uint32_t)(data[3] & 0x0F) << 16) | ((uint32_t)data[4] << 8) | data[5];

    /* RH = raw / 2^20 * 100 (%),  T = raw / 2^20 * 200 - 50 (do C); nhan 10 de giu 1 so le */
    humidity_x10    = (int)(raw_humidity * 1000 / 1048576);
    temperature_x10 = (int)(raw_temperature * 2000 / 1048576) - 500;
}

int dht20_get_temperature(void) { return temperature_x10; }
int dht20_get_humidity(void)    { return humidity_x10; }
