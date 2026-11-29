#include "uart.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdio.h>

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#ifndef UART_TX_BUF_SIZE
#define UART_TX_BUF_SIZE 64U /* ต้องเป็นเลขยกกำลังของ 2 */
#endif

#define UART_TX_BUF_MASK (UART_TX_BUF_SIZE - 1U)

static volatile uint8_t tx_buf[UART_TX_BUF_SIZE];
static volatile uint8_t tx_head = 0;
static volatile uint8_t tx_tail = 0;

static bool uart_enqueue_raw(uint8_t byte) {
    uint8_t next_head = (uint8_t)((tx_head + 1U) & UART_TX_BUF_MASK);
    if (next_head == tx_tail) {
        return false; /* บัฟเฟอร์เต็ม */
    }
    tx_buf[tx_head] = byte;
    tx_head = next_head;

    /* เปิด UDRE Interrupt เพื่อเริ่มส่งจากบัฟเฟอร์ */
    UCSR0B |= (1 << UDRIE0);
    return true;
}

void uart_init(uint32_t baud) {
    uint16_t ubrr = (uint16_t)((F_CPU / (16UL * baud)) - 1UL);
    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)(ubrr & 0xFF);

    /* เปิด Transmitter (TXEN0); รอเปิด UDRIE0 จนกว่าจะมีข้อมูลในคิว */
    UCSR0B = (1 << TXEN0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

bool uart_putc(char c) {
    if (c == '\n') {
        if (!uart_enqueue_raw('\r')) {
            return false;
        }
    }
    return uart_enqueue_raw((uint8_t)c);
}

void uart_puts(const char *str) {
    while (*str) {
        while (!uart_putc(*str)) {
            ; /* รอเฉพาะกรณีบัฟเฟอร์เต็มชั่วคราว */
        }
        str++;
    }
}

void uart_put_uint16(uint16_t val) {
    char buf[6];
    snprintf(buf, sizeof(buf), "%u", (unsigned int)val);
    uart_puts(buf);
}

bool uart_tx_busy(void) {
    uint8_t busy;
    uint8_t old_sreg = SREG;
    cli();
    busy = (tx_head != tx_tail) || ((UCSR0B & (1 << UDRIE0)) != 0);
    SREG = old_sreg;
    return busy;
}

ISR(USART_UDRE_vect) {
    if (tx_head != tx_tail) {
        UDR0 = tx_buf[tx_tail];
        tx_tail = (uint8_t)((tx_tail + 1U) & UART_TX_BUF_MASK);
    }

    if (tx_head == tx_tail) {
        /* ส่งครบทุกไบต์ในบัฟเฟอร์แล้ว ปิด UDRIE0 */
        UCSR0B &= (uint8_t)~(1 << UDRIE0);
    }
}