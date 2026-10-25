#pragma once

#include <rtos/drivers/gpio.h>

#include <soc/stm32f7/ll/clock.h>
#include <soc/stm32f7/pins.h>
#include <soc/stm32f7/registers/gpio.h>

struct gpio_port {
	volatile stm32f7_gpio_registers_t *registers;
	stm32f7_clock_bus_t clock_bus;
	uint32_t clock_mask;
};

constexpr uint32_t STM32F7_GPIO_BACKEND_PORT_MASK = 1u << STM32F7_GPIO_PORT_B;

extern const gpio_port_t stm32f7_gpio_ports[STM32F7_GPIO_PORT_COUNT];
