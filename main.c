#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include "driver/twi.h"
#include "driver/timer.h"
#include "driver/adc.h"

// ฟังก์ชันส่งค่า 1 ไบต์ไปยัง PCF8574
void PCF8574_Write(uint8_t addr,uint8_t data) {
    twi_start();
    twi_write((addr << 1) | 0); // SLA + W (Write bit = 0)
    twi_write(data);                    // ส่งข้อมูลไปคุมขา P0-P7
    twi_stop();
}

int main(void) {
    uint32_t last_sample_ms = 0;
    bool conversion_pending = false;
    uint16_t adc_val_update = 0;
    twi_init();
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
            adc_val *= 0.978;
            conversion_pending = false;
            if(adc_val_update != adc_val){
                /* ใส่ข้อมูลลง TX ring buffer แล้วกลับไปทำงานอื่นใน loop ได้ทันที */
                PCF8574_Write(0x20,(adc_val % 10 << 4)|((adc_val / 10) % 10));
                PCF8574_Write(0x21,(((adc_val /100) % 10) << 4)|(adc_val / 1000));
                adc_val_update = adc_val;
            }
        }
    }
}