#include "adc.h"
#include <avr/io.h>
#include <avr/interrupt.h>

static volatile uint16_t latest_adc_value = 0;
static volatile bool conversion_in_progress = false;

void adc_init(uint8_t channel) {
    /* Reference = AVcc (REFS0 = 1), เลือกช่อง ADC0..ADC7 */
    ADMUX = (1 << REFS0) | (channel & 0x07);
    /* เปิด ADC (ADEN), เปิด ADC Interrupt (ADIE), Prescaler = 128 (16MHz / 128 = 125 kHz) */
    ADCSRA = (1 << ADEN) | (1 << ADIE) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
    /* ปิด Digital Input Buffer บนขาที่เลือกเพื่อลดกระแส */
    DIDR0 |= (1 << (channel & 0x07));
}

void adc_start_conversion(void) {
    if (!conversion_in_progress) {
        conversion_in_progress = true;
        ADCSRA |= (1 << ADSC);
    }
}

bool adc_is_busy(void) {
    return conversion_in_progress;
}

uint16_t adc_read_latest(void) {
    uint16_t val;
    uint8_t old_sreg = SREG;
    cli();
    val = latest_adc_value;
    SREG = old_sreg;
    return val;
}

ISR(ADC_vect) {
    /* อ่าน ADCL ก่อน ADCH เสมอ (หรือใช้ ADC โดยตรงใน avr-libc ที่จัดการลำดับให้) */
    latest_adc_value = ADC;
    conversion_in_progress = false;
}