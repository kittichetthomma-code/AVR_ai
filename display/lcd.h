#ifndef LCD_H
#define LCD_H

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

// Pin Configuration (4-bit mode on PORTD)
#define LCD_DATA_DDR    DDRD
#define LCD_DATA_PORT   PORTD
#define LCD_CTRL_DDR    DDRD
#define LCD_CTRL_PORT   PORTD

#define LCD_RS          PD0
#define LCD_EN          PD1
#define LCD_D4          PD4
#define LCD_D5          PD5
#define LCD_D6          PD6
#define LCD_D7          PD7

// LCD Commands
#define LCD_CLEAR           0x01
#define LCD_HOME            0x02
#define LCD_ENTRY_MODE      0x06
#define LCD_DISPLAY_ON      0x0C
#define LCD_DISPLAY_OFF     0x08
#define LCD_4BIT_2LINE      0x28
#define LCD_SET_DDRAM       0x80

// Function Prototypes
void lcd_init(void);
void lcd_cmd(uint8_t cmd);
void lcd_data(uint8_t data);
void lcd_print(const char *str);
void lcd_set_cursor(uint8_t row, uint8_t col);
void lcd_clear(void);

#endif // LCD_H
