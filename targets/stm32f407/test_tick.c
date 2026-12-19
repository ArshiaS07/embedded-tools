/**
 * @file  test_tick.c
 * @brief The periodic test interrupt (targets/test_tick.h) on the STM32F407, from SysTick.
 *
 * SysTick counts the processor clock, which test programs leave at its reset value (startup.c):
 * the 16 MHz internal oscillator HSI (RM0090 Rev 23 sections 6.2.2 and 6.2.6), with the AHB
 * prescaler at 1 (RCC_CFGR reset value, section 6.3.3). Registers: PM0214 Rev 10 section 4.5
 * (STK_CTRL, STK_LOAD, STK_VAL) and section 4.4.3 (ICSR).
 */
#include "test_tick.h"

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#define CPU_HZ 16000000u

#define STK_CTRL (*(volatile uint32_t *)0xE000E010u)
#define STK_LOAD (*(volatile uint32_t *)0xE000E014u)
#define STK_VAL  (*(volatile uint32_t *)0xE000E018u)
#define ICSR     (*(volatile uint32_t *)0xE000ED04u)

#define STK_CTRL_ENABLE    (1u << 0)
#define STK_CTRL_TICKINT   (1u << 1)
#define STK_CTRL_CLKSOURCE (1u << 2) /* the processor clock, not AHB/8 */
#define STK_LOAD_MAX       0x00FFFFFFu
#define ICSR_PENDSTCLR     (1u << 25)

void SysTick_Handler(void);

/* Written by the main loop while SysTick is stopped; read by SysTick_Handler. */
static void (*volatile tick_fn)(void);

void SysTick_Handler(void)
{
    tick_fn();
}

void tools_test_tick_start(uint32_t rate_hz, void (*fn)(void))
{
    assert(fn != NULL);
    assert(rate_hz != 0u);

    /* A period of N processor clock cycles takes a reload value of N - 1 (section 4.5.2). */
    const uint32_t reload = CPU_HZ / rate_hz - 1u;

    assert(reload >= 1u && reload <= STK_LOAD_MAX);
    tick_fn = fn;
    STK_LOAD = reload;
    STK_VAL = 0u; /* any write clears the counter */
    STK_CTRL = STK_CTRL_CLKSOURCE | STK_CTRL_TICKINT | STK_CTRL_ENABLE;
}

void tools_test_tick_stop(void)
{
    STK_CTRL = 0u;
    ICSR = ICSR_PENDSTCLR; /* drop a request raised before the counter stopped */
    /* The writes complete (DSB) before the next instruction is fetched (ISB): PM0214 sections
     * 3.11.4 and 3.11.5. */
    __asm volatile("dsb\n\tisb" ::: "memory");
}
