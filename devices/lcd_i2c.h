#ifndef LCD_I2C_H
#define LCD_I2C_H
#include <util/delay.h>
#include "../driver/i2c_master.h"
#include <stdint.h>
#include <stdlib.h>

// Default PCF8574 I2C Address (0x27 or 0x3F)
#define LCD_I2C_ADDR    0x27

// PCF8574 Pin Mapping (Standard Backpack)
#define LCD_RS          (1 << 0)
#define LCD_RW          (1 << 1)
#define LCD_EN          (1 << 2)
#define LCD_BACKLIGHT   (1 << 3)

// LCD Commands
#define LCD_CLEAR           0x01
#define LCD_HOME            0x02
#define LCD_ENTRY_MODE      0x06
#define LCD_DISPLAY_ON      0x0C
#define LCD_DISPLAY_OFF     0x08
#define LCD_4BIT_2LINE      0x28
#define LCD_SET_DDRAM       0x80

void lcd_i2c_init(void);
void lcd_i2c_cmd(uint8_t cmd);
void lcd_i2c_data(uint8_t data);
void lcd_i2c_print(const char *str);
void lcd_i2c_set_cursor(uint8_t row, uint8_t col);
void lcd_i2c_clear(void);
void lcd_i2c_home(void);
void lcd_i2c_backlight(uint8_t state);
void lcd_i2c_print_u16(uint16_t value); // Function to print unsigned 16-bit integer

#endif // LCD_I2C_H
