#include "i2c.h"
#include "stm32f411_regs.h"

#define I2C_TIMEOUT_LOOPS 100000UL

static i2c_status_t wait_flag_set(volatile uint32_t *reg, uint32_t mask)
{
    uint32_t loops = I2C_TIMEOUT_LOOPS;
    while (!(*reg & mask)) {
        if (--loops == 0) {
            return I2C_ERR_TIMEOUT;
        }
    }
    return I2C_OK;
}

void i2c_init(void)
{
    /* 1. Enable clocks for GPIOB and I2C1 */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;

    /* 2. PB6 (SCL) / PB7 (SDA) -> AF4 (I2C1), open-drain, pull-up */
    GPIOB->MODER &= ~((3UL << (6 * 2)) | (3UL << (7 * 2)));
    GPIOB->MODER |=  ((2UL << (6 * 2)) | (2UL << (7 * 2))); /* AF mode */
    GPIOB->OTYPER |= (1UL << 6) | (1UL << 7);               /* open-drain */
    GPIOB->PUPDR  &= ~((3UL << (6 * 2)) | (3UL << (7 * 2)));
    GPIOB->PUPDR  |=  ((1UL << (6 * 2)) | (1UL << (7 * 2))); /* pull-up */
    GPIOB->AFR[0] &= ~((0xFUL << (4 * 6)) | (0xFUL << (4 * 7)));
    GPIOB->AFR[0] |=  ((4UL  << (4 * 6)) | (4UL  << (4 * 7))); /* AF4 = I2C1 */

    /* 3. Configure I2C1 timing for 100 kHz standard mode at 16 MHz APB1 */
    I2C1->CR1 &= ~I2C_CR1_PE; /* peripheral must be disabled to configure */
    I2C1->CR2  = 16;          /* APB1 clock in MHz */
    I2C1->CCR  = 80;          /* 16MHz / (2 * 100kHz) = 80 */
    I2C1->TRISE = 17;         /* (1000ns / (1/16MHz)) + 1, max rise time std mode */
    I2C1->CR1 |= I2C_CR1_PE;
}

static i2c_status_t i2c_start(uint8_t addr, uint8_t read)
{
    I2C1->CR1 |= I2C_CR1_ACK;
    I2C1->CR1 |= I2C_CR1_START;

    i2c_status_t st = wait_flag_set(&I2C1->SR1, I2C_SR1_SB);
    if (st != I2C_OK) return st;

    I2C1->DR = (uint8_t)((addr << 1) | (read ? 1 : 0));

    /* Wait for ADDR or AF (NACK on address) */
    uint32_t loops = I2C_TIMEOUT_LOOPS;
    while (!(I2C1->SR1 & (I2C_SR1_ADDR | I2C_SR1_AF))) {
        if (--loops == 0) return I2C_ERR_TIMEOUT;
    }
    if (I2C1->SR1 & I2C_SR1_AF) {
        I2C1->SR1 &= ~I2C_SR1_AF; /* clear AF flag */
        I2C1->CR1 |= I2C_CR1_STOP;
        return I2C_ERR_NACK_ADDR;
    }

    /* Clear ADDR by reading SR1 then SR2 */
    (void)I2C1->SR1;
    (void)I2C1->SR2;
    return I2C_OK;
}

i2c_status_t i2c_write(uint8_t addr, const uint8_t *data, size_t len)
{
    i2c_status_t st = i2c_start(addr, 0);
    if (st != I2C_OK) return st;

    for (size_t i = 0; i < len; i++) {
        st = wait_flag_set(&I2C1->SR1, I2C_SR1_TXE);
        if (st != I2C_OK) { I2C1->CR1 |= I2C_CR1_STOP; return st; }

        if (I2C1->SR1 & I2C_SR1_AF) {
            I2C1->SR1 &= ~I2C_SR1_AF;
            I2C1->CR1 |= I2C_CR1_STOP;
            return I2C_ERR_NACK_DATA;
        }

        I2C1->DR = data[i];
    }

    st = wait_flag_set(&I2C1->SR1, I2C_SR1_TXE);
    if (st != I2C_OK) { I2C1->CR1 |= I2C_CR1_STOP; return st; }

    I2C1->CR1 |= I2C_CR1_STOP;
    return I2C_OK;
}

i2c_status_t i2c_read(uint8_t addr, uint8_t *data, size_t len)
{
    i2c_status_t st = i2c_start(addr, 1);
    if (st != I2C_OK) return st;

    for (size_t i = 0; i < len; i++) {
        if (i == len - 1) {
            I2C1->CR1 &= ~I2C_CR1_ACK; /* NACK the last byte */
            I2C1->CR1 |= I2C_CR1_STOP;
        }

        st = wait_flag_set(&I2C1->SR1, I2C_SR1_RXNE);
        if (st != I2C_OK) return st;

        data[i] = (uint8_t)I2C1->DR;
    }

    return I2C_OK;
}
