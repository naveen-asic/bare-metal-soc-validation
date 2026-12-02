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
    UART_CTL = 0x301;
    return (UART_CTL & 0x301) == 0x301;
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

    for (volatile uint32_t i = 0;
         i < 1000000 && ticks < 5; i++);

    SYST_CSR = 0;
    return ticks >= 5;
}

int main(void)
{
    UART_CTL = 0x301;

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

    uart_print("=== Validation Completed ===\r\n");

    while (1);
}
