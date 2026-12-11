#include "ADS1115.h"
#include "../driver/i2c_master.h"
#include <util/delay.h>
#include <stdint.h>


void ads1115_init(void) {
    i2c_init();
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
    i2c_start();
    i2c_write((ADS1115_ADDR << 1) | I2C_WRITE);
    i2c_write(ADS1115_REG_CONFIG);
    i2c_write(config_msb);
    i2c_write(config_lsb);
    i2c_stop();

    // Wait for conversion to complete (approx. 8ms for 128 SPS)
    _delay_ms(8);
        // 3. Point to Conversion Register
    i2c_start();
    i2c_write((ADS1115_ADDR << 1) | I2C_WRITE); // SLA+W
    i2c_write(ADS1115_REG_CONV);
    i2c_stop();

    // 4. Read 16-bit result (MSB first)
    i2c_start();
    i2c_write((ADS1115_ADDR << 1) | I2C_READ); // SLA+R
    uint8_t msb = i2c_read_ack();
    uint8_t lsb = i2c_read_nack();
    i2c_stop();

    return (int16_t)((msb << 8) | lsb);
    return 0;
}
