#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include <stdio.h>
#include "driver/uart.h"
#include "devices/ADS1115.h"

int main(void) {
    uart_init(9600);
    ads1115_init();

    uart_print("ADS1115 Bare-Metal Ready\r\n");

    while (1) {
        int16_t raw_a0 = ads1115_read_single_ended(1); // Read from AIN1 (channel 1)
        
        // Convert raw value to millivolts (at +/- 4.096V gain, 1 bit = 0.125 mV = 1/8 mV)
        int32_t voltage = ((int32_t)raw_a0 * 125) / 1000;

        char buffer[50];
        snprintf(buffer, sizeof(buffer), "A1: %d mV\r\n", (int)voltage);
        uart_print(buffer);

        _delay_ms(500);
    }
}
