/**
 * @file  test_tick.c
 * @brief The periodic test interrupt (targets/test_tick.h) on the simulated AVR, from
 *        Timer/Counter1 in CTC mode.
 *
 * In CTC mode the counter counts the I/O clock, divided by a prescaler N, from 0 up to OCR1A,
 * then clears and raises the compare match A interrupt: one call every N * (OCR1A + 1) clock
 * cycles (ATmega128A datasheet 8151J, section 20.9.2; TCCR1B section 20.11.3, prescalers Table
 * 20-6; TIMSK 20.11.27; TIFR 20.11.29). F_CPU is the clock simavr runs at
 * (cmake/targets/avr-sim.cmake). The ATmega1284P has the same Timer/Counter1 registers, except
 * that the interrupt mask and flag registers are TIMSK1 and TIFR1 (avr-libc iom1284p.h).
 */
#include "test_tick.h"

#include <assert.h>
#include <avr/interrupt.h>
#include <avr/io.h>
#include <stddef.h>
#include <stdint.h>

#ifdef TIMSK1
#define TICK_TIMSK TIMSK1
#define TICK_TIFR  TIFR1
#else
#define TICK_TIMSK TIMSK
#define TICK_TIFR  TIFR
#endif

/* The prescalers and their clock select bits CS12:0, smallest first. */
static const struct {
    uint16_t divider;
    uint8_t  cs;
} prescalers[] = {{1u, 1u}, {8u, 2u}, {64u, 3u}, {256u, 4u}, {1024u, 5u}};

/* Written by the main loop while the timer is stopped; read by the interrupt handler. */
static void (*volatile tick_fn)(void);

ISR(TIMER1_COMPA_vect)
{
    tick_fn();
}

void tools_test_tick_start(uint32_t rate_hz, void (*fn)(void))
{
    uint8_t  cs = 0u;
    uint32_t count = 0u; /* prescaled clock cycles per call: OCR1A + 1 */

    assert(fn != NULL);
    assert(rate_hz != 0u);

    /* The smallest prescaler whose count fits OCR1A's 16 bits gives the nearest rate. */
    for (size_t i = 0u; i < sizeof prescalers / sizeof prescalers[0] && cs == 0u; ++i) {
        count = F_CPU / prescalers[i].divider / rate_hz;
        if (count <= (uint32_t)UINT16_MAX + 1u) {
            cs = prescalers[i].cs;
        }
    }
    assert(cs != 0u && count >= 2u);

    tick_fn = fn;
    TCCR1B = 0u; /* no clock while it is set up */
    TCCR1A = 0u;
    TCNT1 = 0u;
    OCR1A = (uint16_t)(count - 1u);
    TICK_TIFR = (uint8_t)(1u << OCF1A); /* a stale match flag clears when written with one */
    TICK_TIMSK |= (uint8_t)(1u << OCIE1A);
    TCCR1B = (uint8_t)((1u << WGM12) | cs); /* CTC, TOP = OCR1A (WGM13:0 = 4) */
    sei();
}

void tools_test_tick_stop(void)
{
    TCCR1B = 0u;
    TICK_TIMSK &= (uint8_t)~(1u << OCIE1A);
    TICK_TIFR = (uint8_t)(1u << OCF1A); /* drop a match raised before the stop */
}
