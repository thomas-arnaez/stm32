#pragma once

#include <soc/stm32f7/device.h>
#include <soc/stm32f7/ll/clock.h>
#include <soc/stm32f7/registers/rcc.h>

typedef struct {
	stm32f7_clock_bus_t bus;
	uint32_t enable_mask;
	uint32_t select_mask;
	uint32_t pclk1_bits;
	uint32_t hsi_bits;
} stm32f7_peripheral_clock_t;

static inline const stm32f7_peripheral_clock_t *stm32f7_usart_clock(
	const struct stm32f7_usart_registers *usart) {
	static constexpr stm32f7_peripheral_clock_t usart3 = {
		.bus = STM32F7_CLOCK_BUS_APB1,
		.enable_mask = STM32F7_RCC_APB1ENR_USART3EN,
		.select_mask = STM32F7_RCC_DCKCFGR2_USART3SEL_MASK,
		.pclk1_bits = STM32F7_RCC_DCKCFGR2_USART3SEL_PCLK1,
		.hsi_bits = STM32F7_RCC_DCKCFGR2_USART3SEL_HSI,
	};
	return (uintptr_t)usart == STM32F7_USART3_BASE ? &usart3 : nullptr;
}

static inline const stm32f7_peripheral_clock_t *stm32f7_i2c_clock(
	const struct stm32f7_i2c_registers *i2c) {
	static constexpr stm32f7_peripheral_clock_t i2c1 = {
		.bus = STM32F7_CLOCK_BUS_APB1,
		.enable_mask = STM32F7_RCC_APB1ENR_I2C1EN,
		.select_mask = STM32F7_RCC_DCKCFGR2_I2C1SEL_MASK,
		.pclk1_bits = STM32F7_RCC_DCKCFGR2_I2C1SEL_PCLK1,
		.hsi_bits = STM32F7_RCC_DCKCFGR2_I2C1SEL_HSI,
	};
	return (uintptr_t)i2c == STM32F7_I2C1_BASE ? &i2c1 : nullptr;
}
