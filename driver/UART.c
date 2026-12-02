#include "uart.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdio.h>

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

void uart_init(unsigned int BAUD) {
    uint16_t ubrr = (F_CPU / (16UL * BAUD)) - 1;
    // Set baud rate (12-bit value across UBRR0H and UBRR0L)
    UBRR0H = (unsigned char)(ubrr >> 8);
    UBRR0L = (unsigned char)ubrr;

    // Enable receiver and transmitter
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);

    // Frame format: 8 data bits, 1 stop bit, no parity (8N1)
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void uart_transmit(unsigned char data) {
    // Wait until transmit buffer is empty
    while (!(UCSR0A & (1 << UDRE0))) {
        ;
    }
    UDR0 = data;
}

unsigned char uart_receive(void) {
    // Wait until data is received
    while (!(UCSR0A & (1 << RXC0))) {
        ;
    }
    return UDR0;
}

void uart_print(const char *str) {
    while (*str) {
        uart_transmit((unsigned char)*str++);
    }
}