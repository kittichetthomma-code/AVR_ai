#include "lcd.h"

static void lcd_enable_pulse(void) {
    LCD_CTRL_PORT |= (1 << LCD_EN);
    _delay_us(1);
    LCD_CTRL_PORT &= ~(1 << LCD_EN);
    _delay_us(50);
}

static void lcd_send_nibble(uint8_t nibble) {
    LCD_DATA_PORT &= ~((1 << LCD_D4) | (1 << LCD_D5) | (1 << LCD_D6) | (1 << LCD_D7));
    if (nibble & 0x01) LCD_DATA_PORT |= (1 << LCD_D4);
    if (nibble & 0x02) LCD_DATA_PORT |= (1 << LCD_D5);
    if (nibble & 0x04) LCD_DATA_PORT |= (1 << LCD_D6);
    if (nibble & 0x08) LCD_DATA_PORT |= (1 << LCD_D7);
    lcd_enable_pulse();
}

void lcd_cmd(uint8_t cmd) {
    LCD_CTRL_PORT &= ~(1 << LCD_RS); // RS = 0 for command
    lcd_send_nibble(cmd >> 4);
    lcd_send_nibble(cmd & 0x0F);
    if (cmd == LCD_CLEAR || cmd == LCD_HOME) {
        _delay_ms(2);
    }
}

void lcd_data(uint8_t data) {
    LCD_CTRL_PORT |= (1 << LCD_RS);  // RS = 1 for data
    lcd_send_nibble(data >> 4);
    lcd_send_nibble(data & 0x0F);
}

void lcd_init(void) {
    LCD_CTRL_DDR |= (1 << LCD_RS) | (1 << LCD_EN);
    LCD_DATA_DDR |= (1 << LCD_D4) | (1 << LCD_D5) | (1 << LCD_D6) | (1 << LCD_D7);

    _delay_ms(20); // Wait for LCD power-on

    LCD_CTRL_PORT &= ~(1 << LCD_RS);
    lcd_send_nibble(0x03);
    _delay_ms(5);
    lcd_send_nibble(0x03);
    _delay_us(150);
    lcd_send_nibble(0x03);
    lcd_send_nibble(0x02); // Set 4-bit mode

    lcd_cmd(LCD_4BIT_2LINE);
    lcd_cmd(LCD_DISPLAY_ON);
    lcd_cmd(LCD_ENTRY_MODE);
    lcd_cmd(LCD_CLEAR);
}

void lcd_print(const char *str) {
    while (*str) {
        lcd_data((uint8_t)(*str++));
    }
}

void lcd_set_cursor(uint8_t row, uint8_t col) {
    uint8_t row_offsets[] = {0x00, 0x40, 0x14, 0x54};
    if (row < 4) {
        lcd_cmd(LCD_SET_DDRAM | (col + row_offsets[row]));
    }
}

void lcd_clear(void) {
    lcd_cmd(LCD_CLEAR);
}
