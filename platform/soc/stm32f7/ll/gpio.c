#include <platform/assert.h>

#include <soc/stm32f7/pins.h>
#include <soc/stm32f7/registers.h>
#include <soc/stm32f7/ll/gpio.h>

static stm32f7_gpio_registers_t* gpio_registers(
	stm32f7_gpio_port_id_t port) {
	switch (port) {
		case STM32F7_GPIO_PORT_A:
			return (stm32f7_gpio_registers_t*)STM32F7_GPIOA_BASE;
		case STM32F7_GPIO_PORT_B:
			return (stm32f7_gpio_registers_t*)STM32F7_GPIOB_BASE;
		case STM32F7_GPIO_PORT_C:
			return (stm32f7_gpio_registers_t*)STM32F7_GPIOC_BASE;
		case STM32F7_GPIO_PORT_D:
			return (stm32f7_gpio_registers_t*)STM32F7_GPIOD_BASE;
	}

	return nullptr;
}

void stm32f7_gpio_ll_configure(
	stm32f7_gpio_pin_t pin,
	const stm32f7_gpio_config_t* config) {
	ASSERT(config != nullptr);
	ASSERT(pin.number < STM32F7_GPIO_PIN_COUNT);
	ASSERT(config->mode <= STM32F7_GPIO_MODE_ANALOG);
	ASSERT(config->output_type <= STM32F7_GPIO_OUTPUT_TYPE_OPEN_DRAIN);
	ASSERT(config->speed <= STM32F7_GPIO_OUTPUT_SPEED_VERY_HIGH);
	ASSERT(config->pull <= STM32F7_GPIO_PULL_DOWN);

	if (config->mode == STM32F7_GPIO_MODE_AF) {
		ASSERT(config->alternate <= 15u);
	}

	stm32f7_gpio_registers_t* const gpio =
		gpio_registers(pin.port);

	ASSERT(gpio != nullptr);

	const uint32_t mode_shift = pin.number * 2u;

	gpio->otyper =
		(gpio->otyper & ~(1u << pin.number)) |
		((uint32_t)config->output_type << pin.number);

	gpio->ospeedr =
		(gpio->ospeedr & ~(3u << mode_shift)) |
		((uint32_t)config->speed << mode_shift);

	gpio->pupdr =
		(gpio->pupdr & ~(3u << mode_shift)) |
		((uint32_t)config->pull << mode_shift);

	if (config->mode == STM32F7_GPIO_MODE_AF) {
		const uint32_t af_index = pin.number / 8u;
		const uint32_t af_shift = (pin.number % 8u) * 4u;

		gpio->afr[af_index] =
			(gpio->afr[af_index] & ~(0xFu << af_shift)) |
			((uint32_t)config->alternate << af_shift);
	}

	gpio->moder =
		(gpio->moder & ~(3u << mode_shift)) |
		((uint32_t)config->mode << mode_shift);
}
