#include <rtos/drivers/gpio.h>
#include <rtos/internal/drivers/gpio/stm32f7.h>

#include <platform/assert.h>

#include <soc/stm32f7/ll/gpio.h>

bool gpio_configure(const gpio_pin_t *pin, gpio_mode_t mode) {
	ASSERT(pin != nullptr);
	ASSERT(mode == GPIO_INPUT || mode == GPIO_OUTPUT);

	if (!stm32f7_gpio_ll_enable_clock(pin->pin.port)) {
		return false;
	}

	const stm32f7_gpio_config_t config = {
		.mode = mode == GPIO_OUTPUT ? STM32F7_GPIO_MODE_GP_OUTPUT : STM32F7_GPIO_MODE_INPUT,
		.output_type = STM32F7_GPIO_OUTPUT_TYPE_PUSH_PULL,
		.speed = STM32F7_GPIO_OUTPUT_SPEED_LOW,
		.pull = STM32F7_GPIO_PULL_NONE,
	};

	stm32f7_gpio_ll_configure(pin->pin, &config);
	return true;
}

void gpio_set_active(const gpio_pin_t *pin, bool active) {
	ASSERT(pin != nullptr);
	ASSERT(pin->polarity == GPIO_ACTIVE_HIGH || pin->polarity == GPIO_ACTIVE_LOW);

	const bool drive_high = pin->polarity == GPIO_ACTIVE_LOW ? !active : active;
	stm32f7_gpio_ll_write(pin->pin, drive_high);
}

void gpio_toggle(const gpio_pin_t *pin) {
	ASSERT(pin != nullptr);
	stm32f7_gpio_ll_toggle(pin->pin);
}
