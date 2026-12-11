#ifndef I2C_MASTER_H
#define I2C_MASTER_H

#include <avr/io.h>
#include <stdint.h>

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#define F_SCL 100000UL // 100 kHz Standard Mode

#define I2C_READ  0x01
#define I2C_WRITE 0x00

#define I2C_OK            0
#define I2C_ERR_START     1
#define I2C_ERR_SLA_NACK  2
#define I2C_ERR_DATA_NACK 3

void i2c_init(void);
void i2c_start(void);
uint8_t i2c_write(uint8_t data);
void i2c_stop(void);
uint8_t i2c_read(uint8_t ack);
uint8_t i2c_read_ack(void);
uint8_t i2c_read_nack(void);
#endif // I2C_MASTER_H
