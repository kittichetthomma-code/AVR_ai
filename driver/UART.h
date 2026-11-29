#ifndef UART_H
#define UART_H

#include <stdint.h>
#include <stdbool.h>

void uart_init(uint32_t baud);
bool uart_putc(char c);
void uart_puts(const char *str);
void uart_put_uint16(uint16_t val);
bool uart_tx_busy(void);

#endif