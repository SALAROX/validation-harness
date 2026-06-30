#ifndef UART_H
#define UART_H

#include <stdint.h>
#include <stddef.h>

/* Initialise USART2 on PA2 (TX) / PA3 (RX), 8N1, given baud rate, assuming
 * a 16 MHz HSI system clock (default reset clock on STM32F411 — no PLL
 * configuration performed here to keep the driver self-contained). */
void uart_init(uint32_t baud);

void uart_write_byte(uint8_t b);
uint8_t uart_read_byte(void); /* blocking */

void uart_write(const uint8_t *buf, size_t len);
void uart_read(uint8_t *buf, size_t len); /* blocking */

#endif /* UART_H */
