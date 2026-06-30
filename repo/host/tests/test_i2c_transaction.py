"""
test_i2c_transaction.py

These tests assume a real I2C device is wired to PB6 (SCL) / PB7 (SDA) on
the board. Defaults below assume a common I2C EEPROM (e.g. 24LC256-style,
7-bit address 0x50) for the write/read round-trip test, and an
intentionally-unused address for the NACK test.

Adjust DEVICE_ADDR / UNUSED_ADDR to match your actual test hardware.
"""

from harness import FirmwareError
import pytest

DEVICE_ADDR = 0x50      # adjust to your connected I2C device's 7-bit address
UNUSED_ADDR = 0x0A      # an address known to have nothing listening on the bus


def test_i2c_nack_on_absent_device(client):
    """Writing to an address nothing is listening on should surface as a
    clean NACK error from the firmware, not a hang or a silent success."""
    with pytest.raises(FirmwareError) as exc_info:
        client.i2c_write(UNUSED_ADDR, b"\x00")
    assert exc_info.value.status in (1, 3)  # NACK_ADDR or TIMEOUT


def test_i2c_write_then_read_roundtrip(client):
    """Write a known byte pattern to a register on the test device, then
    read it back and confirm it matches.

    NOTE: this assumes the connected device behaves like a simple EEPROM
    (write [addr_byte][data] then read back from the same address) — adjust
    the byte sequence below to match your actual test device's protocol.
    """
    test_pattern = bytes([0xDE, 0xAD, 0xBE, 0xEF])
    register = 0x00

    client.i2c_write(DEVICE_ADDR, bytes([register]) + test_pattern)
    client.i2c_write(DEVICE_ADDR, bytes([register]))  # set read pointer
    readback = client.i2c_read(DEVICE_ADDR, len(test_pattern))

    assert readback == test_pattern


def test_i2c_read_respects_requested_length(client):
    n = 8
    readback = client.i2c_read(DEVICE_ADDR, n)
    assert len(readback) == n
