#include <soc/stm32f7/ll/clock.h>

#include <platform/assert.h>
#include <soc/stm32f7/registers.h>

static volatile uint32_t *clock_enable_register(stm32f7_clock_bus_t bus) {
	volatile stm32f7_rcc_registers_t *const rcc =
		(volatile stm32f7_rcc_registers_t *)(uintptr_t)STM32F7_RCC_BASE;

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
