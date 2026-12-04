#ifndef TWI_H
#define TWI_H

#include <avr/io.h>
#include <util/twi.h>
#include <stdint.h>

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#define F_SCL 100000UL // 100 kHz Standard Mode
#define TWBR_VAL (((F_CPU / F_SCL) - 16) / 2)

#define TWI_READ  0x01
#define TWI_WRITE 0x00

#define TWI_OK            0
#define TWI_ERR_START     1
#define TWI_ERR_SLA_NACK  2
#define TWI_ERR_DATA_NACK 3

void twi_init(void);
uint8_t twi_start(void);
uint8_t twi_write(uint8_t data);
void twi_stop(void);
uint8_t twi_read_ack(void);
uint8_t twi_read_nack(void);

#endif // TWI_H
