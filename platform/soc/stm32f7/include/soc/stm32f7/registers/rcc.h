#pragma once

#include <stddef.h>
#include <stdint.h>

typedef struct stm32f7_rcc_registers {
	volatile uint32_t cr;
	volatile uint32_t pllcfgr;
	volatile uint32_t cfgr;
	volatile uint32_t cir;

	volatile uint32_t ahb1rstr;
	volatile uint32_t ahb2rstr;
	volatile uint32_t ahb3rstr;
	uint32_t reserved0;

	volatile uint32_t apb1rstr;
	volatile uint32_t apb2rstr;
	uint32_t reserved1[2];

	volatile uint32_t ahb1enr;
	volatile uint32_t ahb2enr;
	volatile uint32_t ahb3enr;
	uint32_t reserved2;

	volatile uint32_t apb1enr;
	volatile uint32_t apb2enr;
	uint32_t reserved3[2];

	volatile uint32_t ahb1lpenr;
	volatile uint32_t ahb2lpenr;
	volatile uint32_t ahb3lpenr;
	uint32_t reserved4;

	volatile uint32_t apb1lpenr;
	volatile uint32_t apb2lpenr;
	uint32_t reserved5[2];

	volatile uint32_t bdcr;
	volatile uint32_t csr;
	uint32_t reserved6[2];

	volatile uint32_t sscgr;
	volatile uint32_t plli2scfgr;
	volatile uint32_t pllsaicfgr;
	volatile uint32_t dckcfgr1;
	volatile uint32_t dckcfgr2;
} stm32f7_rcc_registers_t;

static_assert(offsetof(stm32f7_rcc_registers_t, cr) == 0x00);
static_assert(offsetof(stm32f7_rcc_registers_t, cfgr) == 0x08);
static_assert(offsetof(stm32f7_rcc_registers_t, ahb1rstr) == 0x10);
static_assert(offsetof(stm32f7_rcc_registers_t, apb1rstr) == 0x20);
static_assert(offsetof(stm32f7_rcc_registers_t, ahb1enr) == 0x30);
static_assert(offsetof(stm32f7_rcc_registers_t, apb1enr) == 0x40);
static_assert(offsetof(stm32f7_rcc_registers_t, apb2enr) == 0x44);
static_assert(offsetof(stm32f7_rcc_registers_t, ahb1lpenr) == 0x50);
static_assert(offsetof(stm32f7_rcc_registers_t, apb1lpenr) == 0x60);
static_assert(offsetof(stm32f7_rcc_registers_t, bdcr) == 0x70);
static_assert(offsetof(stm32f7_rcc_registers_t, sscgr) == 0x80);
static_assert(offsetof(stm32f7_rcc_registers_t, dckcfgr2) == 0x90);
static_assert(sizeof(stm32f7_rcc_registers_t) == 0x94);

constexpr uint32_t STM32F7_RCC_CR_HSIRDY = 1u << 1u;

constexpr uint32_t STM32F7_RCC_CFGR_SW_MASK = 3u << 0u;
constexpr uint32_t STM32F7_RCC_CFGR_SW_HSI = 0u << 0u;
constexpr uint32_t STM32F7_RCC_CFGR_SWS_MASK = 3u << 2u;
constexpr uint32_t STM32F7_RCC_CFGR_SWS_HSI = 0u << 2u;
constexpr uint32_t STM32F7_RCC_CFGR_HPRE_SHIFT = 4u;
constexpr uint32_t STM32F7_RCC_CFGR_HPRE_MASK = 0xFu << STM32F7_RCC_CFGR_HPRE_SHIFT;
constexpr uint32_t STM32F7_RCC_CFGR_PPRE1_SHIFT = 10u;
constexpr uint32_t STM32F7_RCC_CFGR_PPRE1_MASK = 7u << STM32F7_RCC_CFGR_PPRE1_SHIFT;

constexpr uint32_t STM32F7_RCC_DCKCFGR2_USART3SEL_MASK = 3u << 4u;
constexpr uint32_t STM32F7_RCC_DCKCFGR2_USART3SEL_PCLK1 = 0u << 4u;
constexpr uint32_t STM32F7_RCC_DCKCFGR2_USART3SEL_HSI = 2u << 4u;

constexpr uint32_t STM32F7_RCC_DCKCFGR2_I2C1SEL_MASK = 3u << 16u;
constexpr uint32_t STM32F7_RCC_DCKCFGR2_I2C1SEL_PCLK1 = 0u << 16u;
constexpr uint32_t STM32F7_RCC_DCKCFGR2_I2C1SEL_HSI = 2u << 16u;
