#include <soc/stm32f7/ll/clock.h>

#include <platform/assert.h>
#include <soc/stm32f7/clock_map.h>
#include <soc/stm32f7/device.h>
#include <soc/stm32f7/registers/rcc.h>

static stm32f7_rcc_registers_t *const rcc = (stm32f7_rcc_registers_t *)STM32F7_RCC_BASE;

static volatile uint32_t *clock_enable_register(stm32f7_clock_bus_t bus) {
	switch (bus) {
	case STM32F7_CLOCK_BUS_AHB1:
		return &rcc->ahb1enr;
	case STM32F7_CLOCK_BUS_AHB2:
		return &rcc->ahb2enr;
	case STM32F7_CLOCK_BUS_AHB3:
		return &rcc->ahb3enr;
	case STM32F7_CLOCK_BUS_APB1:
		return &rcc->apb1enr;
	case STM32F7_CLOCK_BUS_APB2:
		return &rcc->apb2enr;
	default:
		return nullptr;
	}
}

bool stm32f7_clock_ll_enable(stm32f7_clock_bus_t bus, uint32_t mask) {
	volatile uint32_t *const enable_register = clock_enable_register(bus);
	ASSERT(enable_register != nullptr);
	ASSERT(mask != 0u);

	*enable_register |= mask;
	return (*enable_register & mask) == mask;
}

bool stm32f7_clock_ll_disable(stm32f7_clock_bus_t bus, uint32_t mask) {
	volatile uint32_t *const enable_register = clock_enable_register(bus);
	ASSERT(enable_register != nullptr);
	ASSERT(mask != 0u);

	*enable_register &= ~mask;
	return (*enable_register & mask) == 0u;
}

bool stm32f7_clock_ll_is_enabled(stm32f7_clock_bus_t bus, uint32_t mask) {
	volatile uint32_t *const enable_register = clock_enable_register(bus);
	ASSERT(enable_register != nullptr);
	ASSERT(mask != 0u);

	return (*enable_register & mask) == mask;
}

static bool enable_peripheral_clock(const stm32f7_peripheral_clock_t *clock) {
	ASSERT(clock != nullptr);
	return stm32f7_clock_ll_enable(clock->bus, clock->enable_mask);
}

bool stm32f7_clock_ll_enable_usart(const struct stm32f7_usart_registers *usart) {
	return enable_peripheral_clock(stm32f7_usart_clock(usart));
}

bool stm32f7_clock_ll_enable_i2c(const struct stm32f7_i2c_registers *i2c) {
	return enable_peripheral_clock(stm32f7_i2c_clock(i2c));
}

static uint32_t hsi_pclk1_hz(void) {
	const uint32_t cfgr = rcc->cfgr;
	if ((cfgr & STM32F7_RCC_CFGR_SW_MASK) != STM32F7_RCC_CFGR_SW_HSI ||
		(cfgr & STM32F7_RCC_CFGR_SWS_MASK) != STM32F7_RCC_CFGR_SWS_HSI) {
		return 0u;
	}

	/* RCC_CFGR encodes the AHB and APB1 divisors as powers of two. */
	static constexpr uint8_t ahb_shift[] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 6, 7, 8, 9};
	static constexpr uint8_t apb_shift[] = {0, 0, 0, 0, 1, 2, 3, 4};
	const uint32_t hpre = (cfgr & STM32F7_RCC_CFGR_HPRE_MASK) >> STM32F7_RCC_CFGR_HPRE_SHIFT;
	const uint32_t ppre1 = (cfgr & STM32F7_RCC_CFGR_PPRE1_MASK) >> STM32F7_RCC_CFGR_PPRE1_SHIFT;
	return STM32F7_HSI_HZ >> (ahb_shift[hpre] + apb_shift[ppre1]);
}

static bool select_kernel_clock(
	const stm32f7_peripheral_clock_t *clock,
	stm32f7_clock_source_t source,
	uint32_t *kernel_hz) {
	ASSERT(clock != nullptr);
	ASSERT(kernel_hz != nullptr);
	ASSERT(source == STM32F7_CLOCK_SOURCE_PCLK1 || source == STM32F7_CLOCK_SOURCE_HSI);

	if ((rcc->cr & STM32F7_RCC_CR_HSIRDY) == 0u) {
		return false;
	}

	const bool use_pclk1 = source == STM32F7_CLOCK_SOURCE_PCLK1;
	const uint32_t hz = use_pclk1 ? hsi_pclk1_hz() : STM32F7_HSI_HZ;
	if (hz == 0u) {
		return false;
	}

	const uint32_t mask = clock->select_mask;
	const uint32_t bits = use_pclk1 ? clock->pclk1_bits : clock->hsi_bits;
	rcc->dckcfgr2 = (rcc->dckcfgr2 & ~mask) | bits;
	if ((rcc->dckcfgr2 & mask) != bits) {
		return false;
	}

	*kernel_hz = hz;
	return true;
}

bool stm32f7_clock_ll_select_usart(
	const struct stm32f7_usart_registers *usart,
	stm32f7_clock_source_t source,
	uint32_t *kernel_hz) {
	return select_kernel_clock(stm32f7_usart_clock(usart), source, kernel_hz);
}

bool stm32f7_clock_ll_select_i2c(
	const struct stm32f7_i2c_registers *i2c,
	stm32f7_clock_source_t source,
	uint32_t *kernel_hz) {
	return select_kernel_clock(stm32f7_i2c_clock(i2c), source, kernel_hz);
}
