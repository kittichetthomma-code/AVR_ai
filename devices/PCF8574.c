#include "pcf8574.h"
#include <avr/io.h>
#include <util/twi.h>

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#define TWI_TIMEOUT_LOOPS 20000U

/* เก็บสถานะ port ล่าสุดของแต่ละแอดเดรส (รองรับสูงสุด 8 ตัวต่อช่วง address) */
static uint8_t port_cache[8] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

static uint8_t addr_to_slot(uint8_t addr_7bit) {
    return (uint8_t)(addr_7bit & 0x07U);
}

static bool twi_wait_twint(void) {
    uint16_t guard = TWI_TIMEOUT_LOOPS;
    while (!(TWCR & (1 << TWINT))) {
        if (--guard == 0U) {
            return false;
        }
    }
    return true;
}

static bool twi_start(uint8_t sla_rw) {
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);
    if (!twi_wait_twint()) {
        return false;
    }

    uint8_t status = TW_STATUS;
    if ((status != TW_START) && (status != TW_REP_START)) {
        return false;
    }

    TWDR = sla_rw;
    TWCR = (1 << TWINT) | (1 << TWEN);
    if (!twi_wait_twint()) {
        return false;
    }

    status = TW_STATUS;
    if ((sla_rw & 0x01U) == 0U) {
        return (status == TW_MT_SLA_ACK);
    }
    return (status == TW_MR_SLA_ACK);
}

static void twi_stop(void) {
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
}

void pcf8574_init(uint8_t addr_7bit, uint32_t scl_hz) {
    /* เปิด internal pull-up บน PC4 (SDA) และ PC5 (SCL) เผื่อทดสอบเบื้องต้น (ควรมี external pull-up 4.7k) */
    PORTC |= (1 << PC4) | (1 << PC5);

    /* Prescaler = 1 (TWPS1:0 = 00): SCL = F_CPU / (16 + 2 * TWBR) */
    TWSR = 0x00;
    if (scl_hz == 0UL) {
        scl_hz = 100000UL;
    }
    uint32_t denom = 16UL + (2UL * scl_hz);
    uint32_t twbr_val = (F_CPU >= denom) ? ((F_CPU / denom)) : 1UL;
    if (twbr_val > 255UL) {
        twbr_val = 255UL;
    }
    TWBR = (uint8_t)twbr_val;
    TWCR = (1 << TWEN);

    port_cache[addr_to_slot(addr_7bit)] = 0xFF;
}

bool pcf8574_write_port(uint8_t addr_7bit, uint8_t value) {
    uint8_t sla_w = (uint8_t)((addr_7bit << 1) | TW_WRITE);
    if (!twi_start(sla_w)) {
        twi_stop();
        return false;
    }

    TWDR = value;
    TWCR = (1 << TWINT) | (1 << TWEN);
    if (!twi_wait_twint() || (TW_STATUS != TW_MT_DATA_ACK)) {
        twi_stop();
        return false;
    }

    twi_stop();
    port_cache[addr_to_slot(addr_7bit)] = value;
    return true;
}

bool pcf8574_read_port(uint8_t addr_7bit, uint8_t *value) {
    if (!value) {
        return false;
    }

    uint8_t sla_r = (uint8_t)((addr_7bit << 1) | TW_READ);
    if (!twi_start(sla_r)) {
        twi_stop();
        return false;
    }

    /* อ่าน 1 ไบต์แล้วส่ง NACK เพื่อจบการอ่าน */
    TWCR = (1 << TWINT) | (1 << TWEN);
    if (!twi_wait_twint() || (TW_STATUS != TW_MR_DATA_NACK)) {
        twi_stop();
        return false;
    }

    *value = TWDR;
    twi_stop();
    return true;
}

bool pcf8574_write_pin(uint8_t addr_7bit, uint8_t pin, bool state) {
    if (pin > 7U) {
        return false;
    }

    uint8_t slot = addr_to_slot(addr_7bit);
    uint8_t next_val = port_cache[slot];
    if (state) {
        next_val |= (uint8_t)(1U << pin);
    } else {
        next_val &= (uint8_t)~(1U << pin);
    }
    return pcf8574_write_port(addr_7bit, next_val);
}

bool pcf8574_read_pin(uint8_t addr_7bit, uint8_t pin, bool *state) {
    if ((pin > 7U) || !state) {
        return false;
    }

    uint8_t slot = addr_to_slot(addr_7bit);
    /* ดึงขาที่ต้องการอ่านขึ้นเป็น 1 ก่อน เพื่อไม่ให้ถูกดึง LOW ค้างจากเอาต์พุตเดิม */
    uint8_t prep_val = (uint8_t)(port_cache[slot] | (1U << pin));
    if (!pcf8574_write_port(addr_7bit, prep_val)) {
        return false;
    }

    uint8_t raw = 0;
    if (!pcf8574_read_port(addr_7bit, &raw)) {
        return false;
    }

    *state = ((raw & (uint8_t)(1U << pin)) != 0U);
    return true;
}