#ifndef LCD_AIP31068_H
#define LCD_AIP31068_H
#include <stdint.h>

#define AIP31068_ADDR 0x3E // 7-bit I2C Address

void lcd_send_cmd(uint8_t cmd);
void lcd_send_data(uint8_t data);
void lcd_init(void);
void lcd_set_cursor(uint8_t col, uint8_t row);
void lcd_print(const char *str);

#endif // LCD_AIP31068_H