#include "timer.h"
#include <avr/io.h>
#include <avr/interrupt.h>

static volatile uint32_t ms_ticks = 0;

void timer0_init_ms(void) {
    /* CTC mode: WGM01 = 1 */
    TCCR0A = (1 << WGM01);
    /* Prescaler = 64 (สำหรับ 16 MHz: 16MHz / 64 = 250 kHz -> 250 ticks = 1 ms) */
    TCCR0B = (1 << CS01) | (1 << CS00);
    /* เปรียบเทียบที่ 249 (นับ 0..249 = 250 ครั้ง) */
    OCR0A = 249;
    /* เปิด Timer0 Compare Match A Interrupt */
    TIMSK0 = (1 << OCIE0A);
}

uint32_t timer0_millis(void) {
    uint32_t m;
    uint8_t old_sreg = SREG;
    cli();
    m = ms_ticks;
    SREG = old_sreg;
    return m;
}

ISR(TIMER0_COMPA_vect) {
    ms_ticks++;
}