#include "lcd_i2c.h"

static uint8_t backlight_state = LCD_BACKLIGHT;

static void pcf8574_write(uint8_t data) {
    twi_start();
    twi_write((LCD_I2C_ADDR << 1) | 0); // SLA+W
    twi_write(data | backlight_state);
    twi_stop();
}

static void lcd_pulse_enable(uint8_t data) {
    pcf8574_write(data | LCD_EN);
    _delay_us(1);
    pcf8574_write(data & ~LCD_EN);
    _delay_us(50);
}

static void lcd_write_4bits(uint8_t nibble_with_ctrl) {
    pcf8574_write(nibble_with_ctrl);
    lcd_pulse_enable(nibble_with_ctrl);
}

static void lcd_send(uint8_t value, uint8_t mode) {
    uint8_t high_nibble = (value & 0xF0) | mode;
    uint8_t low_nibble  = ((value << 4) & 0xF0) | mode;
    lcd_write_4bits(high_nibble);
    lcd_write_4bits(low_nibble);
}

void lcd_i2c_cmd(uint8_t cmd) {
    lcd_send(cmd, 0);
    if (cmd == LCD_CLEAR || cmd == LCD_HOME) {
        _delay_ms(2);
    }
}

void lcd_i2c_data(uint8_t data) {
    lcd_send(data, LCD_RS);
}

void lcd_i2c_init(void) {
    twi_init();
    _delay_ms(50); // Wait for LCD power-on

    pcf8574_write(0x00);
    _delay_ms(1000);

    // 4-bit initialization sequence
    lcd_write_4bits(0x30);
    _delay_ms(5);
    lcd_write_4bits(0x30);
    _delay_us(150);
    lcd_write_4bits(0x20); // Switch to 4-bit mode

    lcd_i2c_cmd(LCD_4BIT_2LINE);
    lcd_i2c_cmd(LCD_DISPLAY_ON);
    lcd_i2c_clear();
    lcd_i2c_cmd(LCD_ENTRY_MODE);
    lcd_i2c_cmd(LCD_HOME);

}

void lcd_i2c_print(const char *str) {
    while (*str) {
        lcd_i2c_data((uint8_t)(*str++));
    }
}

void lcd_i2c_set_cursor(uint8_t row, uint8_t col) {
    uint8_t row_offsets[] = {0x00, 0x40, 0x14, 0x54};
    if (row < 4) {
        lcd_i2c_cmd(LCD_SET_DDRAM | (col + row_offsets[row]));
    }
}

void lcd_i2c_clear(void) {
    lcd_i2c_cmd(LCD_CLEAR);
}

void lcd_i2c_backlight(uint8_t state) {
    backlight_state = state ? LCD_BACKLIGHT : 0x00;
    pcf8574_write(0x00);
}
