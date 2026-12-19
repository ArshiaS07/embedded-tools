/**
 * @file  startup.c
 * @brief Reset and exit for test programs on the STM32F407: the vector table, the reset
 *        handler, and an exit that reports the program's status to the debugger.
 *
 * Output and exit go through Arm semihosting (newlib's librdimon). The runner, probe-rs, prints
 * what the program writes and returns its exit status. A fault, or an exception no test
 * expects, ends the program with status 98, a value no test returns. The clock stays at its
 * reset value, the 16 MHz internal oscillator.
 */
#include <stdint.h>
#include <stdlib.h>

int  main(void);
void initialise_monitor_handles(void);

/* Defined by stm32f407.ld. */
extern uint32_t data_load, data_start, data_end, bss_start, bss_end, stack_top;

void Reset_Handler(void);
void Fault_Handler(void);
void SVC_Handler(void) __attribute__((weak, alias("Fault_Handler")));
void PendSV_Handler(void) __attribute__((weak, alias("Fault_Handler")));
void SysTick_Handler(void) __attribute__((weak, alias("Fault_Handler")));
void __wrap__exit(int status);
void _init(void);
void _fini(void);

void Reset_Handler(void)
{
    /* FPU on: CP10 and CP11 full access in CPACR (PM0214 Rev 10 section 4.6.6). */
    volatile uint32_t *cpacr = (volatile uint32_t *)0xE000ED88u;
    *cpacr |= 0xFu << 20;
    __asm volatile("dsb\n\tisb" ::: "memory");

    for (uint32_t *s = &data_load, *d = &data_start; d < &data_end;) {
        *d++ = *s++;
    }
    for (uint32_t *d = &bss_start; d < &bss_end;) {
        *d++ = 0u;
    }
    initialise_monitor_handles();
    exit(main());
}

void Fault_Handler(void)
{
    __wrap__exit(98);
}

/*
 * Ends the program with its status. newlib's _exit uses SYS_EXIT, which on 32-bit Arm carries
 * no status unless the debugger advertises the extended exit, and probe-rs does not. The link
 * wraps _exit (-Wl,--wrap=_exit), so exit(), abort() and a failed assert all end here.
 * SYS_EXIT_EXTENDED (0x20) takes {reason, subcode}: reason ADP_Stopped_ApplicationExit
 * (0x20026), subcode the status (Arm semihosting specification).
 */
void __wrap__exit(int status)
{
    uint32_t           block[2] = {0x20026u, (uint32_t)status};
    register uint32_t  r0 __asm("r0") = 0x20u;
    register uint32_t *r1 __asm("r1") = block;
    __asm volatile("bkpt 0xAB" : : "r"(r0), "r"(r1) : "memory");
    for (;;) {
    }
}

/* newlib's exit() calls _fini, which crti.o and crtn.o define; -nostartfiles leaves those out
 * and nothing here needs them. */
void _init(void)
{
}

void _fini(void)
{
}

/* The Cortex-M4 core exceptions, from the initial stack pointer to SysTick (PM0214 section
 * 2.3.4). No peripheral interrupts: a test that needs one brings its own. */
__attribute__((section(".isr_vector"), used)) static void (*const vectors[16])(void) = {
    (void (*)(void))&stack_top, /* initial stack pointer */
    Reset_Handler,
    Fault_Handler, /* NMI */
    Fault_Handler, /* HardFault */
    Fault_Handler, /* MemManage */
    Fault_Handler, /* BusFault */
    Fault_Handler, /* UsageFault */
    0,
    0,
    0,
    0,
    SVC_Handler,
    Fault_Handler, /* DebugMonitor */
    0,
    PendSV_Handler,
    SysTick_Handler,
};
