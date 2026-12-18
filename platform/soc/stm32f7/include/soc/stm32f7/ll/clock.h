#pragma once

#include <stdbool.h>
#include <stdint.h>

typedef enum : uint8_t {
	STM32F7_CLOCK_BUS_AHB1,
	STM32F7_CLOCK_BUS_AHB2,
	STM32F7_CLOCK_BUS_AHB3,
	STM32F7_CLOCK_BUS_APB1,
	STM32F7_CLOCK_BUS_APB2,
} stm32f7_clock_bus_t;

/* Results reflect all bits in the nonzero mask. Stop users before disabling. */
bool stm32f7_clock_ll_enable(stm32f7_clock_bus_t bus, uint32_t mask);
bool stm32f7_clock_ll_disable(stm32f7_clock_bus_t bus, uint32_t mask);
bool stm32f7_clock_ll_is_enabled(stm32f7_clock_bus_t bus, uint32_t mask);
