#ifndef I2C_H
#define I2C_H

#include <stdint.h>
#include <stddef.h>

typedef enum {
    I2C_OK = 0,
    I2C_ERR_NACK_ADDR,   /* device did not ACK its address */
    I2C_ERR_NACK_DATA,   /* device NACKed a data byte */
    I2C_ERR_TIMEOUT,
} i2c_status_t;

/* Initialise I2C1 on PB6 (SCL) / PB7 (SDA), standard mode (100 kHz),
 * assuming 16 MHz APB1 clock. */
void i2c_init(void);

/* Write `len` bytes to 7-bit address `addr`. Returns I2C_OK or an error. */
i2c_status_t i2c_write(uint8_t addr, const uint8_t *data, size_t len);

/* Read `len` bytes from 7-bit address `addr`. Returns I2C_OK or an error. */
i2c_status_t i2c_read(uint8_t addr, uint8_t *data, size_t len);

#endif /* I2C_H */
