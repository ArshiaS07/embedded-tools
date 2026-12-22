/**
 * @file  tick_and_atomic.c
 * @brief The periodic test interrupt runs and stops, and 16-bit atomic objects shared with it are
 *        never seen half old and half new.
 *
 * Each side stores 0x00FF and 0x0100 in turn into an object that the other side loads: an access
 * torn between its two bytes gives 0x0000 or 0x01FF. Only the main loop can be interrupted within
 * an access, so its loads of from_tick test the atomic load and its stores to from_main the
 * atomic store. On AVR the accesses are targets/avr/atomic.c.
 */
#include "test_tick.h"

#include <stdatomic.h>
#include <stdbool.h>
#include <stdint.h>

#define TICKS 4000u
#define RATE  10000u /* Hz */

static _Atomic uint16_t from_tick = 0x00FFu;
static _Atomic uint16_t from_main = 0x00FFu;
static _Atomic uint16_t ticks;
static _Atomic bool     torn_store;

/** True for the two values that are ever stored. */
static bool whole(uint16_t v)
{
    return v == 0x00FFu || v == 0x0100u;
}

/** The value stored at step n: the two in turn. */
static uint16_t value(uint16_t n)
{
    return (n & 1u) != 0u ? 0x00FFu : 0x0100u;
}

/**
 * Waits a pseudo-random time, up to 7 passes of a loop. On a simulated CPU the interrupt and the
 * main loop are both exactly periodic, and without this the interrupt can fall at the same few
 * places of the loop every time, never within an access. A 16-bit Galois LFSR of maximal length,
 * x^16 + x^14 + x^13 + x^11 + 1.
 */
static void vary(void)
{
    static uint16_t lfsr = 1u;

    lfsr = (uint16_t)((lfsr >> 1) ^ ((lfsr & 1u) != 0u ? 0xB400u : 0u));
    for (volatile uint8_t i = lfsr & 7u; i != 0u; --i) {
    }
}

static void on_tick(void)
{
    const uint16_t n = atomic_load_explicit(&ticks, memory_order_relaxed);

    if (!whole(atomic_load_explicit(&from_main, memory_order_relaxed))) {
        atomic_store_explicit(&torn_store, true, memory_order_relaxed);
    }
    atomic_store_explicit(&from_tick, value(n), memory_order_relaxed);
    atomic_store_explicit(&ticks, (uint16_t)(n + 1u), memory_order_relaxed);
}

int main(void)
{
    uint16_t step = 0u;

    tools_test_tick_start(RATE, on_tick);
    while (atomic_load_explicit(&ticks, memory_order_relaxed) < TICKS) {
        if (!whole(atomic_load_explicit(&from_tick, memory_order_relaxed))) {
            return 1;
        }
        atomic_store_explicit(&from_main, value(step++), memory_order_relaxed);
        vary();
    }
    tools_test_tick_stop();
    if (atomic_load_explicit(&torn_store, memory_order_relaxed)) {
        return 2;
    }

    const uint16_t stopped = atomic_load_explicit(&ticks, memory_order_relaxed);
    for (volatile uint16_t i = 0u; i < 5000u; ++i) {
    }
    return atomic_load_explicit(&ticks, memory_order_relaxed) == stopped ? 0 : 3;
}
