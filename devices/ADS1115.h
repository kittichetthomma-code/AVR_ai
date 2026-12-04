#ifndef ADS1115_H
#define ADS1115_H

#include <stdint.h>

// ADS1115 Definitions
#define ADS1115_ADDR        0x48 // ADDR connected to GND
#define ADS1115_REG_CONV    0x00 // Conversion Register
#define ADS1115_REG_CONFIG  0x01 // Configuration Register

void ads1115_init(void);
int16_t ads1115_read_single_ended(uint8_t channel);

#endif // ADS1115_H
