#ifndef UART_H
#define UART_H

#include <stdint.h>
#include <stdbool.h>

void uart_init(unsigned int baud);
void uart_transmit(uint8_t data);
uint8_t uart_receive(void);
void uart_print(const char *str);

#endif