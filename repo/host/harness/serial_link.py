"""
serial_link.py

Thin wrapper around pyserial for talking to the STM32F411 firmware over
UART. Kept deliberately small and separate from protocol.py so the framing
logic can be unit-tested independently of an actual serial port if needed.
"""

from __future__ import annotations

import serial


class SerialLink:
    def __init__(self, port: str, baudrate: int = 115200, timeout: float = 1.0):
        self._ser = serial.Serial(port=port, baudrate=baudrate, timeout=timeout)

    def write(self, data: bytes) -> None:
        self._ser.write(data)

    def read(self, n: int) -> bytes:
        data = self._ser.read(n)
        if len(data) != n:
            raise TimeoutError(
                f"expected {n} bytes from device, got {len(data)} "
                f"(check wiring/port/baud, or that firmware is running)"
            )
        return data

    def close(self) -> None:
        self._ser.close()

    def __enter__(self) -> "SerialLink":
        return self

    def __exit__(self, *exc_info) -> None:
        self.close()
