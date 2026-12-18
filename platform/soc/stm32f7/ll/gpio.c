#include <platform/assert.h>

#include <soc/stm32f7/device.h>
#include <soc/stm32f7/ll/clock.h>
#include <soc/stm32f7/ll/gpio.h>
#include <soc/stm32f7/registers/gpio.h>

typedef struct {
	stm32f7_gpio_registers_t* registers;
	uint32_t clock_mask;
} gpio_port_t;

static const gpio_port_t ports[STM32F7_GPIO_PORT_COUNT] = {
	[STM32F7_GPIO_PORT_A] = {
		.registers = (stm32f7_gpio_registers_t*)STM32F7_GPIOA_BASE,
		.clock_mask = STM32F7_RCC_AHB1ENR_GPIOAEN,
	},
	[STM32F7_GPIO_PORT_B] = {
		.registers = (stm32f7_gpio_registers_t*)STM32F7_GPIOB_BASE,
		.clock_mask = STM32F7_RCC_AHB1ENR_GPIOBEN,
	},
	[STM32F7_GPIO_PORT_C] = {
		.registers = (stm32f7_gpio_registers_t*)STM32F7_GPIOC_BASE,
		.clock_mask = STM32F7_RCC_AHB1ENR_GPIOCEN,
	},
	[STM32F7_GPIO_PORT_D] = {
		.registers = (stm32f7_gpio_registers_t*)STM32F7_GPIOD_BASE,
		.clock_mask = STM32F7_RCC_AHB1ENR_GPIODEN,
	},
};

static const gpio_port_t* gpio_port(stm32f7_gpio_port_id_t port) {
	ASSERT(port < STM32F7_GPIO_PORT_COUNT);
	ASSERT(ports[port].registers != nullptr);
	return &ports[port];
}

static stm32f7_gpio_registers_t* gpio_registers(stm32f7_gpio_pin_t pin) {
	ASSERT(pin.number < STM32F7_GPIO_PIN_COUNT);
	return gpio_port(pin.port)->registers;
}

bool stm32f7_gpio_ll_enable_clock(stm32f7_gpio_port_id_t port) {
	return stm32f7_clock_ll_enable(STM32F7_CLOCK_BUS_AHB1, gpio_port(port)->clock_mask);
}

void stm32f7_gpio_ll_configure(
	stm32f7_gpio_pin_t pin,
	const stm32f7_gpio_config_t* config) {
	ASSERT(config != nullptr);
	ASSERT(config->mode <= STM32F7_GPIO_MODE_ANALOG);
	ASSERT(config->output_type <= STM32F7_GPIO_OUTPUT_TYPE_OPEN_DRAIN);
	ASSERT(config->speed <= STM32F7_GPIO_OUTPUT_SPEED_VERY_HIGH);
	ASSERT(config->pull <= STM32F7_GPIO_PULL_DOWN);

	if (config->mode == STM32F7_GPIO_MODE_AF) {
		ASSERT(config->alternate <= 15u);
	}

	stm32f7_gpio_registers_t* const gpio = gpio_registers(pin);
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

void stm32f7_gpio_ll_write(stm32f7_gpio_pin_t pin, bool high) {
	stm32f7_gpio_registers_t* const gpio = gpio_registers(pin);
	const uint32_t bit = 1u << pin.number;
	gpio->bsrr = high ? bit : (bit << 16u);
}

bool stm32f7_gpio_ll_read(stm32f7_gpio_pin_t pin) {
	const stm32f7_gpio_registers_t* const gpio = gpio_registers(pin);
	return (gpio->idr & (1u << pin.number)) != 0u;
}

void stm32f7_gpio_ll_toggle(stm32f7_gpio_pin_t pin) {
	stm32f7_gpio_registers_t* const gpio = gpio_registers(pin);
	const uint32_t bit = 1u << pin.number;
	gpio->bsrr = (gpio->odr & bit) != 0u ? (bit << 16u) : bit;
}
