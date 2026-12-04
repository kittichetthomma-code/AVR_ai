#include "twi.h"

#define TWI_STATUS_MASK 0xF8

void twi_init(void) {
    // 1. Set PC4 and PC5 as inputs (clear bits in DDRC)
    DDRC &= ~((1 << PC4) | (1 << PC5));
    // 2. Enable internal pull-up resistors (set bits in PORTC)
    PORTC |= (1 << PC4) | (1 << PC5);
    TWSR = 0x00;            // Prescaler = 1
    TWBR = (uint8_t)TWBR_VAL;
}

uint8_t twi_start(void) {
    uint8_t twst;

    // Reset TWI control register
    TWCR = 0;

    // Transmit START condition
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)));

    twst = TW_STATUS & TWI_STATUS_MASK;
    if ((twst != TW_START) && (twst != TW_REP_START)) {
        return TWI_ERR_START;
    }

    return TWI_OK;
}

uint8_t twi_write(uint8_t data) {
    uint8_t twst;

    TWDR = data;
    TWCR = (1 << TWINT) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)));

    twst = TW_STATUS & TWI_STATUS_MASK;
    if (twst != TW_MT_DATA_ACK) {
        return TWI_ERR_DATA_NACK;
    }

    return TWI_OK;
}

void twi_stop(void) {
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
}

uint8_t twi_read_ack(void) {
    TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWEA);
    while (!(TWCR & (1 << TWINT)));
    return TWDR;
}

uint8_t twi_read_nack(void) {
    TWCR = (1 << TWINT) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)));
    return TWDR;
}