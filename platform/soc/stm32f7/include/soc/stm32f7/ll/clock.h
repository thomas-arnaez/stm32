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

typedef enum : uint8_t {
	STM32F7_CLOCK_SOURCE_PCLK1,
	STM32F7_CLOCK_SOURCE_HSI,
} stm32f7_clock_source_t;

/* Results reflect all bits in the nonzero mask. Stop users before disabling. */
bool stm32f7_clock_ll_enable(stm32f7_clock_bus_t bus, uint32_t mask);
bool stm32f7_clock_ll_disable(stm32f7_clock_bus_t bus, uint32_t mask);
bool stm32f7_clock_ll_is_enabled(stm32f7_clock_bus_t bus, uint32_t mask);

/* Stop the peripheral and serialize RCC changes. Bus gates are independent.
 * PCLK1 requires HSI as the stable system clock. An unavailable source or
 * failed selection returns false and leaves *kernel_hz unchanged.
 * After a rate change, obtain the new rate and retime before restarting. */
bool stm32f7_clock_ll_select_usart3(stm32f7_clock_source_t source, uint32_t *kernel_hz);
bool stm32f7_clock_ll_select_i2c1(stm32f7_clock_source_t source, uint32_t *kernel_hz);
