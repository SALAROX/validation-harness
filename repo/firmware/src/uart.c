#include "uart.h"
#include "stm32f411_regs.h"

#define SYSCLK_HZ 16000000UL /* HSI, no PLL configured */

void uart_init(uint32_t baud)
{
    /* 1. Enable clocks for GPIOA and USART2 */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

    /* 2. Configure PA2 (TX) and PA3 (RX) as alternate function AF7 (USART2) */
    GPIOA->MODER &= ~((3UL << (2 * 2)) | (3UL << (3 * 2)));
    GPIOA->MODER |=  ((2UL << (2 * 2)) | (2UL << (3 * 2))); /* AF mode */
    GPIOA->AFR[0] &= ~((0xFUL << (4 * 2)) | (0xFUL << (4 * 3)));
    GPIOA->AFR[0] |=  ((7UL  << (4 * 2)) | (7UL  << (4 * 3))); /* AF7 = USART2 */

    /* 3. Configure baud rate. BRR = SYSCLK / baud (simplified, no fractional
     *    rounding correction — accurate enough for common baud rates at
     *    16 MHz, e.g. 9600/115200). */
    USART2->BRR = SYSCLK_HZ / baud;

    /* 4. Enable USART, TX and RX */
    USART2->CR1 |= USART_CR1_UE | USART_CR1_TE | USART_CR1_RE;
}

void uart_write_byte(uint8_t b)
{
    while (!(USART2->SR & USART_SR_TXE)) {
        /* wait for transmit data register empty */
    }
    USART2->DR = b;
}

uint8_t uart_read_byte(void)
{
    while (!(USART2->SR & USART_SR_RXNE)) {
        /* wait for received data ready */
    }
    return (uint8_t)USART2->DR;
}

void uart_write(const uint8_t *buf, size_t len)
{
    for (size_t i = 0; i < len; i++) {
        uart_write_byte(buf[i]);
    }
}

void uart_read(uint8_t *buf, size_t len)
{
    for (size_t i = 0; i < len; i++) {
        buf[i] = uart_read_byte();
    }
}
