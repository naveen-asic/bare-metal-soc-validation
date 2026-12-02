#ifndef HAL_H
#define HAL_H

#include <stdint.h>

static inline uint32_t read_reg(uintptr_t addr)
{
    return *(volatile uint32_t *)addr;
}

static inline void write_reg(uintptr_t addr, uint32_t value)
{
    *(volatile uint32_t *)addr = value;
}

static inline int wait_for_irq(
    volatile uint32_t *counter,
    uint32_t target,
    uint32_t timeout)
{
    while (timeout > 0) {
        if (*counter >= target)
            return 1;
        timeout--;
    }

    return (*counter >= target);
}

#endif
