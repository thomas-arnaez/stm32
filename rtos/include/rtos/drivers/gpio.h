#pragma once

#include <stdbool.h>
#include <stdint.h>

typedef struct gpio_port gpio_port_t;

typedef enum : uint8_t {
	GPIO_ACTIVE_HIGH,
	GPIO_ACTIVE_LOW,
} gpio_polarity_t;

typedef enum : uint8_t {
	GPIO_INPUT,
	GPIO_OUTPUT,
} gpio_mode_t;

typedef struct {
	const gpio_port_t *port;
	uint8_t number;
	gpio_polarity_t polarity;
} gpio_pin_t;

/* Returns false if the port clock cannot be enabled. */
bool gpio_configure(const gpio_pin_t *pin, gpio_mode_t mode);
void gpio_set_active(const gpio_pin_t *pin, bool active);
void gpio_toggle(const gpio_pin_t *pin);
