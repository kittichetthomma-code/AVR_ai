#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <stdio.h>
#include "driver/i2c_master.h"
#include "driver/timer.h"
#include "driver/adc.h"
#include "display/liquid_crystal_i2c.h"

// ฟังก์ชันส่งค่า 1 ไบต์ไปยัง PCF8574
void PCF8574_Write(uint8_t addr,uint8_t data) {
    i2c_master_start(addr, 0); // เริ่มต้น I2C และส่ง address ของ PCF8574 (0x27) พร้อม bit R/W = 0 (Write)
    i2c_master_write(data);                    // ส่งข้อมูลไปคุมขา P0-P7
    i2c_master_stop();
}

int main(void) {
        // 1. Set PC4 and PC5 as inputs (clear bits in DDRC)
    DDRC &= ~((1 << PC4) | (1 << PC5));

    // 2. Enable internal pull-up resistors (set bits in PORTC)
    PORTC |= (1 << PC4) | (1 << PC5);
    
    LiquidCrystalDevice_t device = lq_init(0x27, 20, 4, LCD_5x8DOTS); // intialize 4-lines display

    lq_turnOnBacklight(&device); // simply turning on the backlight

    lq_print(&device, "Hello world!");
    lq_setCursor(&device, 1, 0); // moving cursor to the next line
    lq_print(&device, "How are you?");
    uint32_t last_sample_ms = 0;
    bool conversion_pending = false;
    uint16_t adc_val_update = 0;
    i2c_master_init(100000); // Initialize I2C with 100kHz frequency
    timer0_init_ms();
    adc_init(0);
    sei();
    while (1) {
        uint32_t now = timer0_millis();

        if ((now - last_sample_ms) >= 100) {
            last_sample_ms = now;
            adc_start_conversion();
            conversion_pending = true;
        }
        if (conversion_pending && !adc_is_busy()) {
            uint16_t adc_val = adc_read_latest();
            float voltage = adc_val * (5.0 / 1023.0); // Assuming a 10-bit ADC and a reference voltage of 5V
            adc_val *= 0.978;
            conversion_pending = false;
            if(adc_val_update != adc_val){
                /* ใส่ข้อมูลลง TX ring buffer แล้วกลับไปทำงานอื่นใน loop ได้ทันที */
                PCF8574_Write(0x20,(adc_val % 10 << 4)|((adc_val / 10) % 10));
                PCF8574_Write(0x21,(((adc_val /100) % 10) << 4)|(adc_val / 1000));
                adc_val_update = adc_val;
                lq_setCursor(&device, 0, 0);
                char buffer[21];
                snprintf(buffer, sizeof(buffer), "Voltage: %4d mV", (int)(voltage * 1000));
                lq_print(&device, buffer);
            }
        }
    }
}