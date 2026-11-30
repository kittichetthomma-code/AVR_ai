#ifndef PCF8574_H
#define PCF8574_H

#include <stdint.h>
#include <stdbool.h>

/* 7-bit I2C address: 0x20..0x27 (PCF8574) หรือ 0x38..0x3F (PCF8574A) */
void pcf8574_init(uint8_t addr_7bit, uint32_t scl_hz);

/* เขียนค่า 8 บิตออกทุกขา (บิต 0..7 -> P0..P7) */
bool pcf8574_write_port(uint8_t addr_7bit, uint8_t value);

/* อ่านค่า 8 บิตจากทุกขา */
bool pcf8574_read_port(uint8_t addr_7bit, uint8_t *value);

/* ตั้งค่าเฉพาะบิต (pin: 0..7, state: true=HIGH/input pull-up, false=LOW) */
bool pcf8574_write_pin(uint8_t addr_7bit, uint8_t pin, bool state);

/* อ่านค่าเฉพาะบิต (pin: 0..7) โดยตั้งบิตนั้นเป็น 1 ก่อนอ่าน */
bool pcf8574_read_pin(uint8_t addr_7bit, uint8_t pin, bool *state);

#endif