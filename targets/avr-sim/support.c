/**
 * @file  support.c
 * @brief Output and exit for test programs on an AVR in simavr (cmake/targets/avr-sim.cmake).
 *
 * stdout and stderr go to USART0, whose output simavr prints. The link wraps main
 * (-Wl,--wrap=main): the program's status goes out as a last line, "[status N]", and the CPU then
 * sleeps with interrupts off, which ends the simulation. simavr's own exit status does not carry
 * the program's, so run/simavr-run reads that line. A failed assert prints its message (the build
 * defines __ASSERT_USE_STDERR) and calls abort(), wrapped to end with status 134, as a host shell
 * reports an abort.
 *
 * Only what the ATmega128A and the simulated ATmega1284P share is used: USART0 and sleep. Registers:
 * ATmega128A datasheet 8151J, sections 25.11.1 to 25.11.3 (UDRn, UCSRnA, UCSRnB) and 14.9.1
 * (MCUCR, sleep enable). The baud rate is not set: simavr does not time the USART, and a run on
 * hardware would need it.
 */
#include <avr/interrupt.h>
#include <avr/io.h>
#include <avr/sleep.h>
#include <stdint.h>
#include <stdio.h>

int  __real_main(void);
int  __wrap_main(void);
void __wrap_abort(void);

static int usart0_put(char c, FILE *stream)
{
    (void)stream;
    while (!(UCSR0A & (1 << UDRE0))) {
    }
    UDR0 = (uint8_t)c;
    return 0;
}

static FILE usart0 = FDEV_SETUP_STREAM(usart0_put, NULL, _FDEV_SETUP_WRITE);

/* simavr prints a line as soon as its newline is written. On hardware the last byte would still be
 * shifting out here: wait for TXC0 first. */
static void finish(int status)
{
    printf("[status %d]\n", status);
    cli();
    sleep_enable();
    sleep_cpu();
    for (;;) {
    }
}

int __wrap_main(void)
{
    UCSR0B = (1 << TXEN0);
    stdout = &usart0;
    stderr = &usart0;
    finish(__real_main());
    return 0;
}

void __wrap_abort(void)
{
    finish(134);
}
