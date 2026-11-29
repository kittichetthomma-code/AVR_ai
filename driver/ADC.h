#ifndef ADC_H
#define ADC_H

#include <stdint.h>
#include <stdbool.h>

void adc_init(uint8_t channel);
void adc_start_conversion(void);
bool adc_is_busy(void);
uint16_t adc_read_latest(void);

#endif