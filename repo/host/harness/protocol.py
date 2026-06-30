"""
protocol.py

Host-side implementation of the binary command protocol defined in
firmware/inc/command_protocol.h. Frame layout must stay in sync with that
header — see the comment there for the authoritative definition.
"""

from __future__ import annotations

from dataclasses import dataclass

from .serial_link import SerialLink

CMD_PING = 0x01
CMD_UART_LOOPBACK = 0x02
CMD_I2C_WRITE = 0x03
CMD_I2C_READ = 0x04

STATUS_OK = 0x00
STATUS_I2C_NACK_ADDR = 0x01
STATUS_I2C_NACK_DATA = 0x02
STATUS_I2C_TIMEOUT = 0x03
STATUS_MALFORMED_PAYLOAD = 0xFD
STATUS_PAYLOAD_TOO_LARGE = 0xFE
STATUS_UNKNOWN_COMMAND = 0xFF

_STATUS_NAMES = {
    STATUS_OK: "OK",
    STATUS_I2C_NACK_ADDR: "I2C_NACK_ADDR",
    STATUS_I2C_NACK_DATA: "I2C_NACK_DATA",
    STATUS_I2C_TIMEOUT: "I2C_TIMEOUT",
    STATUS_MALFORMED_PAYLOAD: "MALFORMED_PAYLOAD",
    STATUS_PAYLOAD_TOO_LARGE: "PAYLOAD_TOO_LARGE",
    STATUS_UNKNOWN_COMMAND: "UNKNOWN_COMMAND",
}


class FirmwareError(Exception):
    """Raised when the firmware returns a non-OK status for a command."""

    def __init__(self, status: int):
        self.status = status
        name = _STATUS_NAMES.get(status, f"0x{status:02X}")
        super().__init__(f"firmware returned error status: {name}")


@dataclass
class Response:
    status: int
    payload: bytes


class FirmwareClient:
    """High-level client for talking to the firmware over the command protocol."""

    def __init__(self, link: SerialLink):
        self._link = link

    def _send_command(self, cmd: int, payload: bytes = b"") -> Response:
        if len(payload) > 255:
            raise ValueError("payload too large for single-byte length field")

        frame = bytes([cmd, len(payload)]) + payload
        self._link.write(frame)

        status = self._link.read(1)[0]
        length = self._link.read(1)[0]
        resp_payload = self._link.read(length) if length > 0 else b""

        return Response(status=status, payload=resp_payload)

    def ping(self) -> bool:
        resp = self._send_command(CMD_PING)
        return resp.status == STATUS_OK and resp.payload == b"PONG"

    def uart_loopback(self, data: bytes) -> bytes:
        resp = self._send_command(CMD_UART_LOOPBACK, data)
        if resp.status != STATUS_OK:
            raise FirmwareError(resp.status)
        return resp.payload

    def i2c_write(self, addr: int, data: bytes) -> None:
        resp = self._send_command(CMD_I2C_WRITE, bytes([addr]) + data)
        if resp.status != STATUS_OK:
            raise FirmwareError(resp.status)

    def i2c_read(self, addr: int, read_len: int) -> bytes:
        resp = self._send_command(CMD_I2C_READ, bytes([addr, read_len]))
        if resp.status != STATUS_OK:
            raise FirmwareError(resp.status)
        return resp.payload
