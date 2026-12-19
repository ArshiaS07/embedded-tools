/**
 * @file  atomic.c
 * @brief The 16-bit atomic load and store that avr-gcc calls and no AVR library provides.
 *
 * avr-gcc has no lock-free instruction sequence for a two-byte atomic access, so a C11 atomic
 * load or store of a 16-bit object, an _Atomic size_t for one, compiles to a call to
 * __atomic_load_2 or __atomic_store_2 (GCC manual, "Built-in Functions for Memory Model Aware
 * Atomic Operations"). Other targets get these from libatomic; avr-libc has none, and without
 * this file the link fails. Link it into every AVR program that uses 16-bit atomics.
 *
 * Each function copies the two bytes with interrupts disabled and then restores the status
 * register, so it works from the main loop and from an interrupt handler and leaves the global
 * interrupt enable as it found it. ATOMIC_BLOCK(ATOMIC_RESTORESTATE) from avr-libc's
 * util/atomic.h saves SREG, executes cli, and restores SREG at the end of the block. ATmega128A
 * datasheet 8151J, section 11.3 (SREG bit 7, the global interrupt enable) and section 11.7: no
 * interrupt runs after cli, "even if it occurs simultaneously with the CLI instruction".
 *
 * memorder is not needed. The AVR executes in order, on one core, without a data cache, so only
 * the compiler could reorder memory accesses, and it moves none across this call or across the
 * block's cli and SREG restore (both are compiler memory barriers in util/atomic.h).
 */
#include <stdint.h>
#include <util/atomic.h>

uint16_t __atomic_load_2(const volatile void *ptr, int memorder);
void     __atomic_store_2(volatile void *ptr, uint16_t val, int memorder);

uint16_t __atomic_load_2(const volatile void *ptr, int memorder)
{
    uint16_t val;

    (void)memorder;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        val = *(const volatile uint16_t *)ptr;
    }
    return val;
}

void __atomic_store_2(volatile void *ptr, uint16_t val, int memorder)
{
    (void)memorder;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        *(volatile uint16_t *)ptr = val;
    }
}
