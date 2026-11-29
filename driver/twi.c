#include "twi.h"

void twi_init(void) {
    TWSR = 0x00;            // Prescaler = 1
    TWBR = (uint8_t)TWBR_VAL;
    TWCR = (1 << TWEN);     // Enable TWI
}

void twi_start(void) {
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)));
}

void twi_stop(void) {
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
}

void twi_write(uint8_t data) {
    TWDR = data;
    TWCR = (1 << TWINT) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)));
}
// ฟังก์ชันส่งค่า 1 ไบต์ไปยัง PCF8574

