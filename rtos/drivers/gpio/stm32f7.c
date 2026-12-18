#include <rtos/drivers/gpio.h>
#include <rtos/internal/drivers/gpio/stm32f7.h>

#include <platform/assert.h>

#include <soc/stm32f7/ll/clock.h>
#include <soc/stm32f7/registers.h>

enum : uint32_t {
	STM32_GPIO_MODE_INPUT = 0b00,
	STM32_GPIO_MODE_OUTPUT = 0b01,
	STM32_GPIO_MODE_ALTERNATE = 0b10,
	STM32_GPIO_MODE_ANALOG = 0b11,
};

const gpio_port_t stm32f7_gpio_ports[STM32F7_GPIO_PORT_COUNT] = {
	[STM32F7_GPIO_PORT_B] = {
		.registers = (volatile stm32f7_gpio_registers_t *)(uintptr_t)STM32F7_GPIOB_BASE,
		.clock_bus = STM32F7_CLOCK_BUS_AHB1,
		.clock_mask = STM32F7_RCC_AHB1ENR_GPIOBEN,
	},
};

static void assert_pin(const gpio_pin_t *pin) {
	ASSERT(pin != nullptr);
	ASSERT(pin->port != nullptr);
	ASSERT(pin->port->registers != nullptr);
	ASSERT(pin->number < STM32F7_GPIO_PIN_COUNT);
}

bool gpio_configure(const gpio_pin_t *pin, gpio_mode_t mode) {
	assert_pin(pin);
	ASSERT(mode == GPIO_INPUT || mode == GPIO_OUTPUT);

	if (!stm32f7_clock_ll_enable(pin->port->clock_bus, pin->port->clock_mask)) {
		return false;
	}

	const uint32_t hardware_mode = mode == GPIO_OUTPUT ? STM32_GPIO_MODE_OUTPUT : STM32_GPIO_MODE_INPUT;
	const uint32_t shift = (uint32_t)pin->number * 2u;
	const uint32_t mask = 0b11u << shift;

	volatile uint32_t *const moder = &pin->port->registers->moder;

	*moder = (*moder & ~mask) | ((hardware_mode << shift) & mask);
	return true;
}

void gpio_set_active(const gpio_pin_t *pin, bool active) {
	assert_pin(pin);
	ASSERT(pin->polarity == GPIO_ACTIVE_HIGH || pin->polarity == GPIO_ACTIVE_LOW);

	const bool drive_high = pin->polarity == GPIO_ACTIVE_LOW ? !active : active;
	const uint32_t bit = 1u << pin->number;

	/* Lower 16 bits set; upper 16 bits reset. */
	pin->port->registers->bsrr = drive_high ? bit : (bit << 16u);
}

void gpio_toggle(const gpio_pin_t *pin) {
	assert_pin(pin);

	const uint32_t bit = 1u << pin->number;

	pin->port->registers->bsrr = (pin->port->registers->odr & bit) ? (bit << 16u) : bit;
}
