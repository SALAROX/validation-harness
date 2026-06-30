"""
conftest.py

Adds a --port CLI option so tests can target whichever serial port the
STM32F4 board is enumerated on, and provides a shared `client` fixture.

Run with:
    pytest tests/ --port /dev/ttyUSB0
"""

import pytest

from harness import SerialLink, FirmwareClient


def pytest_addoption(parser):
    parser.addoption(
        "--port",
        action="store",
        default="/dev/ttyUSB0",
        help="Serial port the STM32F4 board is connected on",
    )
    parser.addoption(
        "--baud",
        action="store",
        default=115200,
        type=int,
        help="Baud rate to use for the serial link",
    )


@pytest.fixture(scope="session")
def client(request):
    port = request.config.getoption("--port")
    baud = request.config.getoption("--baud")

    with SerialLink(port=port, baudrate=baud) as link:
        fw_client = FirmwareClient(link)

        if not fw_client.ping():
            pytest.fail(
                f"Firmware did not respond to PING on {port}. "
                f"Check the board is flashed, powered, and on the right port."
            )

        yield fw_client
