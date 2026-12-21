#pragma once

#include <stdbool.h>
#include <stdint.h>

typedef enum : uint8_t {
	STM32F7_GPIO_PORT_A,
	STM32F7_GPIO_PORT_B,
	STM32F7_GPIO_PORT_C,
	STM32F7_GPIO_PORT_D,
} stm32f7_gpio_port_id_t;

constexpr uint8_t STM32F7_GPIO_PORT_COUNT = STM32F7_GPIO_PORT_D + 1u;
constexpr uint8_t STM32F7_GPIO_PIN_COUNT = 16u;

typedef struct {
	stm32f7_gpio_port_id_t port;
	uint8_t number;
} stm32f7_gpio_pin_t;
