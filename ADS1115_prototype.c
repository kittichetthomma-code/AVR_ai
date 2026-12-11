#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include "devices/lcd_i2c.h"

int main(void) {
    lcd_i2c_init();
    lcd_i2c_backlight(1); // Turn on backlight

    while (1) {
        static uint16_t counter = 0;
        lcd_i2c_set_cursor(0, 0);
        lcd_i2c_print("Counter: ");
        lcd_i2c_print_u16(counter++); // Example value to print
        _delay_ms(500);
    }
}
