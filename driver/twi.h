#ifndef TWI_H
#define TWI_H

#include <avr/io.h>
#include <stdint.h>

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#define F_SCL 100000UL // 100 kHz Standard Mode
#define TWBR_VAL (((F_CPU / F_SCL) - 16) / 2)

void twi_init(void);
void twi_start(void);
void twi_stop(void);
void twi_write(uint8_t data);

#endif // TWI_H
