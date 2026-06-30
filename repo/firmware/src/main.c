#include "uart.h"
#include "i2c.h"
#include "command_protocol.h"

int main(void)
{
    uart_init(115200);
    i2c_init();

    /* Hand off to the host command loop — this never returns. The host
     * harness drives all behaviour from here via the UART command protocol,
     * which is what makes this firmware testable against real hardware
     * rather than only via on-target asserts. */
    protocol_run();

    for (;;) {
        /* unreachable */
    }
}
