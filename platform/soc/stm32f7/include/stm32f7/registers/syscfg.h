#pragma once

#include <stddef.h>
#include <stdint.h>

typedef struct stm32f7_syscfg_registers {
	volatile uint32_t memrmp;
	volatile uint32_t pmc;
	volatile uint32_t exticr[4];
	uint32_t reserved0[2];
	volatile uint32_t cmpcr;
} stm32f7_syscfg_registers_t;

static_assert(offsetof(stm32f7_syscfg_registers_t, memrmp) == 0x00);
static_assert(offsetof(stm32f7_syscfg_registers_t, pmc) == 0x04);
static_assert(offsetof(stm32f7_syscfg_registers_t, exticr) == 0x08);
static_assert(offsetof(stm32f7_syscfg_registers_t, cmpcr) == 0x20);
static_assert(sizeof(stm32f7_syscfg_registers_t) == 0x24);
