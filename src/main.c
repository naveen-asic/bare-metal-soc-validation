#include "../include/hal.h"
#include <stdint.h>

#define REG32(addr) (*(volatile uint32_t *)(addr))
#define UART_DR  REG32(0x4000C000)
#define UART_FR  REG32(0x4000C018)
#define UART_CTL REG32(0x4000C030)
#define CPU_ID   REG32(0xE000ED00)

void uart_print(const char *str)
{
    while (*str) {
        while (UART_FR & (1U << 5));
        UART_DR = *str++;
    }
}

int memory_test(void)
{
    volatile uint32_t memory[64];

    for (int i = 0; i < 64; i++)
        memory[i] = 0xA5A50000U + i;

    for (int i = 0; i < 64; i++)
        if (memory[i] != 0xA5A50000U + i)
            return 0;

    return 1;
}

int register_test(void)
{
    write_reg((uintptr_t)&UART_CTL, 0x301);
    return (read_reg((uintptr_t)&UART_CTL) & 0x301) == 0x301;
}

int cpu_test(void)
{
    return ((CPU_ID >> 4) & 0xFFF) == 0xC23;
}


#define SYST_CSR REG32(0xE000E010)
#define SYST_RVR REG32(0xE000E014)
#define SYST_CVR REG32(0xE000E018)

volatile uint32_t ticks;

void SysTick_Handler(void)
{
    ticks++;
}

int interrupt_test(void)
{
    ticks = 0;
    SYST_RVR = 9999;
    SYST_CVR = 0;
    SYST_CSR = 7;

    wait_for_irq(&ticks, 5, 10000000);

    SYST_CSR = 0;
    return ticks >= 5;
}


#define IRQ_ICSR (*(volatile uint32_t *)0xE000ED04U)

int exact_interrupt_test(void)
{
    SYST_CSR = 0;
    IRQ_ICSR = (1U << 25);
    ticks = 0;

    for (int n = 1; n <= 5; n++) {
        IRQ_ICSR = (1U << 26);

        for (volatile uint32_t i = 0;
             i < 100000 && ticks < n; i++);

        if (ticks != n)
            return 0;
    }

    return ticks == 5;
}

int interrupt_mask_test(void)
{
    SYST_CSR = 0;
    IRQ_ICSR = (1U << 25);
    ticks = 0;

    __asm volatile("cpsid i" ::: "memory");
    IRQ_ICSR = (1U << 26);

    __asm volatile("dsb");
    __asm volatile("isb");

    int passed = (ticks == 0) &&
                 ((IRQ_ICSR & (1U << 26)) != 0);

    IRQ_ICSR = (1U << 25);
    __asm volatile("cpsie i" ::: "memory");

    return passed;
}

int interrupt_unmask_test(void)
{
    SYST_CSR = 0;
    IRQ_ICSR = (1U << 25);
    ticks = 0;

    __asm volatile("cpsid i" ::: "memory");
    IRQ_ICSR = (1U << 26);

    int masked = (ticks == 0);

    __asm volatile("cpsie i" ::: "memory");

    for (volatile uint32_t i = 0;
         i < 100000 && ticks == 0; i++);

    return masked && ticks == 1;
}

int main(void)
{
    write_reg((uintptr_t)&UART_CTL, 0x301);

    uart_print("=== SoC Validation Framework ===\r\n");
    uart_print("BOOT TEST: PASS\r\n");

    uart_print(memory_test() ?
        "MEMORY TEST: PASS\r\n" :
        "MEMORY TEST: FAIL\r\n");

    uart_print(register_test() ?
        "MMIO REGISTER TEST: PASS\r\n" :
        "MMIO REGISTER TEST: FAIL\r\n");

    uart_print(cpu_test() ?
        "CPU IDENTIFICATION TEST: PASS\r\n" :
        "CPU IDENTIFICATION TEST: FAIL\r\n");

    uart_print(interrupt_test() ?
        "INTERRUPT TEST: PASS\r\n" :
        "INTERRUPT TEST: FAIL\r\n");

    
    uart_print(exact_interrupt_test() ?
        "EXACT INTERRUPT TEST: PASS\r\n" :
        "EXACT INTERRUPT TEST: FAIL\r\n");

    uart_print(interrupt_mask_test() ?
        "INTERRUPT MASK TEST: PASS\r\n" :
        "INTERRUPT MASK TEST: FAIL\r\n");

    uart_print(interrupt_unmask_test() ?
        "INTERRUPT UNMASK TEST: PASS\r\n" :
        "INTERRUPT UNMASK TEST: FAIL\r\n");

    uart_print("=== Validation Completed ===\r\n");

    while (1);
}
