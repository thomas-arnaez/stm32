#pragma once

#include <stdbool.h>
#include <stdint.h>

typedef struct gpio_pin gpio_pin_t;

typedef enum : uint8_t {
	GPIO_INPUT,
	GPIO_OUTPUT,
} gpio_mode_t;

/* Returns false if the port clock cannot be enabled. */
bool gpio_configure(const gpio_pin_t *pin, gpio_mode_t mode);
void gpio_set_active(const gpio_pin_t *pin, bool active);
void gpio_toggle(const gpio_pin_t *pin);
