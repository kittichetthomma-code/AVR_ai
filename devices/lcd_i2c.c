#include "lcd_i2c.h"

static uint8_t backlight_state = LCD_BACKLIGHT;

static void pcf8574_write(uint8_t data) {
    i2c_start();
    i2c_write(LCD_I2C_ADDR << 1 | I2C_WRITE); // Send address with write bit
    i2c_write(data | backlight_state);
    i2c_stop();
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
        _delay_us(2000); // Clear and Home commands need a longer delay
    }
}

void lcd_i2c_data(uint8_t data) {
    lcd_send(data, LCD_RS);
}

void lcd_i2c_init(void) {
    i2c_init();

    // Wait for LCD power-on stabilization
    _delay_ms(100);

    // Pull RS and R/W low and turn backlight off initially
    backlight_state = 0x00;
    pcf8574_write(0x00);
    _delay_ms(1000);

    // 4-bit initialization sequence (HD44780 datasheet fig. 24)
    lcd_write_4bits(0x30);
    _delay_us(4500);

    lcd_write_4bits(0x30);
    _delay_us(150);
    lcd_write_4bits(0x30);
    // Set to 4-bit interface
    lcd_write_4bits(0x20);

    // Function set, Display ON, Clear, Entry mode, Home
    lcd_i2c_cmd(LCD_4BIT_2LINE);
    lcd_i2c_cmd(LCD_DISPLAY_ON);
    lcd_i2c_cmd(LCD_CLEAR);
    lcd_i2c_cmd(LCD_ENTRY_MODE);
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

void lcd_i2c_backlight(uint8_t state) {
    backlight_state = state ? LCD_BACKLIGHT : 0x00;
    pcf8574_write(0x00);
}

void lcd_i2c_print_u16(uint16_t value) {
    char buffer[6]; // Enough for 5 digits + null terminator
    itoa(value, buffer, 10); // Convert to string in base 10
    lcd_i2c_print(buffer);
}
