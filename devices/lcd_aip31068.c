#define F_CPU 16000000UL // ปรับตามความถี่ Clock ของ AVR ที่ใช้
#include <avr/io.h>
#include <util/delay.h>
#include "lcd_aip31068.h"
#include "../driver/twi.h"

// --- ส่วนควบคุม AIP31068 LCD ---
void lcd_send_cmd(uint8_t cmd) {
    twi_start();
    twi_write(AIP31068_ADDR << 1 | TWI_WRITE); // Write mode (0x7C)
    twi_write(0x00);               // Control byte: Co=0, RS=0 (Command)
    twi_write(cmd);
    twi_stop();
    _delay_us(50);
}

void lcd_send_data(uint8_t data) {
    twi_start();
    twi_write(AIP31068_ADDR << 1 | TWI_WRITE); // Write mode (0x7C)
    twi_write(0x40);               // Control byte: Co=0, RS=1 (Data)
    twi_write(data);
    twi_stop();
    _delay_us(50);
}

void lcd_init(void) {
    _delay_ms(50);          // รอไฟเลี้ยงนิ่งหลังเปิดเครื่อง
    lcd_send_cmd(0x38);     // Function Set: 8-bit, 2 lines, 5x8 dots
    lcd_send_cmd(0x0C);     // Display ON, Cursor OFF, Blink OFF
    lcd_send_cmd(0x01);     // Clear Display
    _delay_ms(2);           // คำสั่ง Clear ใช้เวลานานกว่าปกติ
    lcd_send_cmd(0x06);     // Entry Mode: เลื่อนเคอร์เซอร์ไปทางขวาอัตโนมัติ
}

void lcd_set_cursor(uint8_t col, uint8_t row) {
    uint8_t addr = (row == 0) ? (0x80 + col) : (0xC0 + col);
    lcd_send_cmd(addr);
}

void lcd_print(const char *str) {
    while (*str) {
        lcd_send_data(*str++);
    }
}
