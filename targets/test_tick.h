/**
 * @file  test_tick.h
 * @brief A periodic interrupt for test programs on a target. It calls a function from an
 *        interrupt handler at a fixed rate, so that a test can run code in interrupt context
 *        against its main loop.
 *
 * Each target's test support implements it with one of its timers (targets/<target>/
 * test_tick.c) and links it into every test program through tools::test_support. Firmware does
 * not use it.
 */
#ifndef TOOLS_TEST_TICK_H
#define TOOLS_TEST_TICK_H

#include <stdint.h>

/**
 * Calls fn from the timer's interrupt handler rate_hz times per second, the nearest rate the
 * timer can make, until tools_test_tick_stop(); interrupts are enabled on return. Asserts that
 * fn is not NULL and that the timer can make the rate.
 */
void tools_test_tick_start(uint32_t rate_hz, void (*fn)(void));

/** Stops the calls. Once it returns, fn is not running and does not run again. */
void tools_test_tick_stop(void);

#endif /* TOOLS_TEST_TICK_H */
