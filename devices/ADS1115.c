#include "ADS1115.h"
#include "../driver/twi.h"
#include <util/delay.h>
#include <stdint.h>


void ads1115_init(void) {
    twi_init();
}

int16_t ads1115_read_single_ended(uint8_t channel) {
    // Implementation for reading single-ended input
    if (channel > 3) return 0; // Invalid channel
    // Config Register MSB:
    // Bit 15:    1   = Start single conversion (OS)
    // Bits 14-12: 100 + channel = Single-ended AINx vs GND
    // Bits 11-9: 001 = PGA +/- 4.096V (0.125 mV/bit)
    // Bit 8:     1   = Single-shot mode
    uint8_t config_msb = 0x80 | ((0x04 + channel) << 4) | 0x02 | 0x01;
    uint8_t config_lsb = 0x00; // Default value for other configuration bits
    twi_start();
    twi_write((ADS1115_ADDR << 1) | TWI_WRITE);
    twi_write(ADS1115_REG_CONFIG);
    twi_write(config_msb);
    twi_write(config_lsb);
    twi_stop();

    // Wait for conversion to complete (approx. 8ms for 128 SPS)
    _delay_ms(8);
        // 3. Point to Conversion Register
    twi_start();
    twi_write((ADS1115_ADDR << 1) | TWI_WRITE); // SLA+W
    twi_write(ADS1115_REG_CONV);
    twi_stop();

    // 4. Read 16-bit result (MSB first)
    twi_start();
    twi_write((ADS1115_ADDR << 1) | TWI_READ); // SLA+R
    uint8_t msb = twi_read_ack();
    uint8_t lsb = twi_read_nack();
    twi_stop();

    return (int16_t)((msb << 8) | lsb);
    return 0;
}
