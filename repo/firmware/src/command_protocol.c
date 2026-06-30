#include "command_protocol.h"
#include "uart.h"
#include "i2c.h"

#define MAX_PAYLOAD 64

static void send_response(uint8_t status, const uint8_t *payload, uint8_t len)
{
    uart_write_byte(status);
    uart_write_byte(len);
    if (len > 0) {
        uart_write(payload, len);
    }
}

void protocol_run(void)
{
    uint8_t payload[MAX_PAYLOAD];

    for (;;) {
        uint8_t cmd = uart_read_byte();
        uint8_t len = uart_read_byte();

        if (len > MAX_PAYLOAD) {
            /* Drain and reject oversized frames rather than overflow the buffer */
            for (uint8_t i = 0; i < len; i++) {
                (void)uart_read_byte();
            }
            send_response(0xFE, NULL, 0); /* 0xFE = payload too large */
            continue;
        }

        if (len > 0) {
            uart_read(payload, len);
        }

        switch (cmd) {
        case CMD_PING: {
            const uint8_t pong[4] = { 'P', 'O', 'N', 'G' };
            send_response(0x00, pong, 4);
            break;
        }

        case CMD_UART_LOOPBACK: {
            send_response(0x00, payload, len);
            break;
        }

        case CMD_I2C_WRITE: {
            if (len < 1) {
                send_response(0xFD, NULL, 0); /* 0xFD = malformed payload */
                break;
            }
            uint8_t addr = payload[0];
            i2c_status_t st = i2c_write(addr, &payload[1], (size_t)(len - 1));
            send_response((uint8_t)st, NULL, 0);
            break;
        }

        case CMD_I2C_READ: {
            if (len != 2) {
                send_response(0xFD, NULL, 0);
                break;
            }
            uint8_t addr = payload[0];
            uint8_t read_len = payload[1];
            if (read_len > MAX_PAYLOAD) {
                send_response(0xFE, NULL, 0);
                break;
            }
            uint8_t rx[MAX_PAYLOAD];
            i2c_status_t st = i2c_read(addr, rx, read_len);
            if (st == I2C_OK) {
                send_response(0x00, rx, read_len);
            } else {
                send_response((uint8_t)st, NULL, 0);
            }
            break;
        }

        default:
            send_response(0xFF, NULL, 0); /* unknown command */
            break;
        }
    }
}
