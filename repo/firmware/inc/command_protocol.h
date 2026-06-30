#ifndef COMMAND_PROTOCOL_H
#define COMMAND_PROTOCOL_H

/*
 * Tiny binary command protocol spoken over UART2 between the firmware and
 * the Python host harness (see host/harness/protocol.py for the matching
 * host-side implementation — frame layout must stay in sync).
 *
 * Frame layout (host -> firmware):
 *   [CMD][LEN][PAYLOAD...]
 *     CMD     : 1 byte, command opcode (see CMD_* below)
 *     LEN     : 1 byte, number of payload bytes that follow
 *     PAYLOAD : LEN bytes, command-specific
 *
 * Frame layout (firmware -> host):
 *   [STATUS][LEN][PAYLOAD...]
 *     STATUS  : 1 byte, 0x00 = OK, non-zero = error code (see i2c_status_t
 *               for I2C-related errors; 0xFF = unknown command)
 *     LEN     : 1 byte, number of payload bytes that follow
 *     PAYLOAD : LEN bytes, response data (empty for write-only commands)
 */

#define CMD_PING            0x01 /* payload: none. response: "PONG" (4 bytes) */
#define CMD_UART_LOOPBACK   0x02 /* payload: N bytes. response: same N bytes echoed back */
#define CMD_I2C_WRITE       0x03 /* payload: [addr][data...]. response: none */
#define CMD_I2C_READ        0x04 /* payload: [addr][read_len]. response: read_len bytes */

void protocol_run(void); /* blocking command loop, never returns */

#endif /* COMMAND_PROTOCOL_H */
