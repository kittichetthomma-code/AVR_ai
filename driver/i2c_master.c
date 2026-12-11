#include <avr/io.h>
#include <util/delay.h>
#include "i2c_master.h"

#define SDA_PIN PB0
#define SCL_PIN PB2
#define I2C_DELAY_US 5 // ~100 kHz standard mode

void i2c_init(void) {
    PORTB |= (1 << SDA_PIN) | (1 << SCL_PIN); // Release lines (High)
    DDRB  |= (1 << SDA_PIN) | (1 << SCL_PIN); // Enable open-drain outputs
    USIDR  = 0xFF;                            // Keep SDA high
    USICR  = (1 << USIWM1) | (1 << USICS1) | (1 << USICLK); // 2-wire mode, software clock
    USISR  = (1 << USISIF) | (1 << USIOIF) | (1 << USIPF) | (1 << USIDC); // Clear flags
}

static uint8_t i2c_transfer(uint8_t data, uint8_t bits) {
    USIDR = data;
    // Set 4-bit counter: 16 edges = 8 bits, 2 edges = 1 bit (ACK/NACK)
    USISR = (1 << USIOIF) | ((16 - (bits * 2)) << USICNT0);

    do {
        _delay_us(I2C_DELAY_US);
        USICR = (1 << USIWM1) | (1 << USICS1) | (1 << USICLK) | (1 << USITC); // Toggle SCL
    } while (!(USISR & (1 << USIOIF)));

    _delay_us(I2C_DELAY_US);
    return USIDR;
}

void i2c_start(void) {
    PORTB |= (1 << SCL_PIN);
    while (!(PINB & (1 << SCL_PIN))); // Wait for clock stretching
    _delay_us(I2C_DELAY_US);

    PORTB &= ~(1 << SDA_PIN); // Pull SDA low while SCL is high
    _delay_us(I2C_DELAY_US);
    PORTB &= ~(1 << SCL_PIN); // Pull SCL low
    PORTB |= (1 << SDA_PIN);  // Release SDA
}

void i2c_stop(void) {
    PORTB &= ~(1 << SDA_PIN); // Pull SDA low
    PORTB |= (1 << SCL_PIN);  // Release SCL
    while (!(PINB & (1 << SCL_PIN)));
    _delay_us(I2C_DELAY_US);
    PORTB |= (1 << SDA_PIN);  // Release SDA while SCL is high
    _delay_us(I2C_DELAY_US);
}

// Returns 0 on ACK, 1 on NACK
uint8_t i2c_write(uint8_t data) {
    i2c_transfer(data, 8);
    DDRB &= ~(1 << SDA_PIN);                  // Set SDA as input for ACK
    uint8_t ack = i2c_transfer(0xFF, 1) & 1;  // Read 1 ACK bit
    DDRB |= (1 << SDA_PIN);                   // Reclaim SDA as output
    return ack;
}

// Pass ack = 1 to ACK (read more), ack = 0 to NACK (last byte)
uint8_t i2c_read(uint8_t ack) {
    DDRB &= ~(1 << SDA_PIN);                  // Set SDA as input
    uint8_t data = i2c_transfer(0xFF, 8);     // Shift in 8 bits
    DDRB |= (1 << SDA_PIN);                   // Reclaim SDA as output
    i2c_transfer(ack ? 0x00 : 0xFF, 1);       // Send ACK (0) or NACK (1)
    return data;
}

uint8_t i2c_read_ack(void) {
    return i2c_read(1); // Read with ACK
}
uint8_t i2c_read_nack(void) {
    return i2c_read(0); // Read with NACK
}