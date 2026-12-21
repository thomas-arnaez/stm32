#pragma once

#include <stdbool.h>
#include <stdint.h>

struct stm32f7_usart_registers;
struct stm32f7_i2c_registers;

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

bool stm32f7_clock_ll_enable_usart(const struct stm32f7_usart_registers *usart);
bool stm32f7_clock_ll_enable_i2c(const struct stm32f7_i2c_registers *i2c);

bool stm32f7_clock_ll_select_usart(
	const struct stm32f7_usart_registers *usart,
	stm32f7_clock_source_t source,
	uint32_t *kernel_hz);
bool stm32f7_clock_ll_select_i2c(
	const struct stm32f7_i2c_registers *i2c,
	stm32f7_clock_source_t source,
	uint32_t *kernel_hz);
