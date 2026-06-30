"""
test_uart_loopback.py

Validates UART transport integrity itself: if these fail, the I2C tests'
results can't be trusted either, since they all ride on the same UART link.
"""

import pytest

from harness import FirmwareError


def test_ping_responds(client):
    assert client.ping() is True


def test_loopback_single_byte(client):
    assert client.uart_loopback(b"\x42") == b"\x42"


def test_loopback_empty_payload(client):
    assert client.uart_loopback(b"") == b""


@pytest.mark.parametrize("payload", [
    b"hello",
    bytes(range(0, 32)),       # full range of low byte values, including 0x00
    bytes([0xFF] * 16),        # check no special-casing of 0xFF
    bytes(range(200, 256)),    # high byte values
])
def test_loopback_various_payloads(client, payload):
    assert client.uart_loopback(payload) == payload


def test_loopback_max_payload_size(client):
    payload = bytes([i % 256 for i in range(64)])  # MAX_PAYLOAD in firmware
    assert client.uart_loopback(payload) == payload


def test_loopback_oversized_payload_rejected(client):
    # MAX_PAYLOAD is 64 in firmware; single-byte length field caps frames at
    # 255, so this stays within protocol limits but above firmware's buffer.
    payload = bytes([0xAA] * 100)
    with pytest.raises(FirmwareError):
        client.uart_loopback(payload)
