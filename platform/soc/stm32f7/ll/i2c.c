#include <stdint.h>

#include <platform/assert.h>

#include <soc/stm32f7/registers/i2c.h>
#include <soc/stm32f7/ll/i2c.h>

void stm32f7_i2c_ll_enable(
	stm32f7_i2c_registers_t* i2c) {
	ASSERT(i2c != nullptr);
	i2c->cr1 |= STM32F7_I2C_CR1_PE;
}

void stm32f7_i2c_ll_disable(
	stm32f7_i2c_registers_t* i2c) {
	ASSERT(i2c != nullptr);
	i2c->cr1 &= (~STM32F7_I2C_CR1_PE);
}

void stm32f7_i2c_ll_configure(
	stm32f7_i2c_registers_t* i2c,
	const stm32f7_i2c_config_t* config) {
	ASSERT(i2c != nullptr);
	ASSERT(config != nullptr);
	ASSERT((i2c->cr1 & STM32F7_I2C_CR1_PE) == 0u);
	ASSERT(config->digital_filter <= 0xFu);
	ASSERT(config->presc <= 0xFu);
	ASSERT(config->scldel <= 0xFu);
	ASSERT(config->sdadel <= 0xFu);

	constexpr uint32_t cr1_mask =
    	STM32F7_I2C_CR1_DNF_MASK |
    	STM32F7_I2C_CR1_ANFOFF |
    	STM32F7_I2C_CR1_NOSTRETCH;

	uint32_t cr1 = i2c->cr1 & ~cr1_mask;
	cr1 |= (uint32_t)config->digital_filter << STM32F7_I2C_CR1_DNF_SHIFT;
	if (!config->analog_filter_enabled) {
		cr1 |= STM32F7_I2C_CR1_ANFOFF;
	}
	i2c->cr1 = cr1;

	i2c->timingr =
		((uint32_t)config->presc  << STM32F7_I2C_TIMINGR_PRESC_SHIFT)  |
		((uint32_t)config->scldel << STM32F7_I2C_TIMINGR_SCLDEL_SHIFT) |
		((uint32_t)config->sdadel << STM32F7_I2C_TIMINGR_SDADEL_SHIFT) |
		((uint32_t)config->sclh   << STM32F7_I2C_TIMINGR_SCLH_SHIFT)   |
		((uint32_t)config->scll   << STM32F7_I2C_TIMINGR_SCLL_SHIFT);
}

void stm32f7_i2c_ll_set_interrupt_mask(
	stm32f7_i2c_registers_t* i2c,
	const uint32_t interrupt_mask) {
	ASSERT(i2c != nullptr);
	ASSERT((interrupt_mask & ~STM32F7_I2C_CR1_INTERRUPT_ENABLE_MASK) == 0u);

	i2c->cr1 = (i2c->cr1 & ~STM32F7_I2C_CR1_INTERRUPT_ENABLE_MASK) | interrupt_mask;
}
