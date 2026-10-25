#pragma once

#include <stddef.h>
#include <stdint.h>

typedef struct stm32f7_gpio_registers {
	volatile uint32_t moder;
	volatile uint32_t otyper;
	volatile uint32_t ospeedr;
	volatile uint32_t pupdr;
	volatile uint32_t idr;
	volatile uint32_t odr;
	volatile uint32_t bsrr;
	volatile uint32_t lckr;
	volatile uint32_t afr[2];
} stm32f7_gpio_registers_t;

static_assert(offsetof(stm32f7_gpio_registers_t, moder) == 0x00);
static_assert(offsetof(stm32f7_gpio_registers_t, otyper) == 0x04);
static_assert(offsetof(stm32f7_gpio_registers_t, ospeedr) == 0x08);
static_assert(offsetof(stm32f7_gpio_registers_t, pupdr) == 0x0C);
static_assert(offsetof(stm32f7_gpio_registers_t, idr) == 0x10);
static_assert(offsetof(stm32f7_gpio_registers_t, odr) == 0x14);
static_assert(offsetof(stm32f7_gpio_registers_t, bsrr) == 0x18);
static_assert(offsetof(stm32f7_gpio_registers_t, lckr) == 0x1C);
static_assert(offsetof(stm32f7_gpio_registers_t, afr) == 0x20);
static_assert(sizeof(stm32f7_gpio_registers_t) == 0x28);
