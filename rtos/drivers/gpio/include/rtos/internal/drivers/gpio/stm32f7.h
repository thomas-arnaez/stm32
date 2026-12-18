#pragma once

#include <rtos/drivers/gpio.h>

#include <soc/stm32f7/pins.h>

typedef enum : uint8_t {
	GPIO_ACTIVE_HIGH,
	GPIO_ACTIVE_LOW,
} gpio_polarity_t;

struct gpio_pin {
	stm32f7_gpio_pin_t pin;
	gpio_polarity_t polarity;
};
