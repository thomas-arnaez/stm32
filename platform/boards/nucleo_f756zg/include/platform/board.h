#pragma once

#include <soc/stm32f7/device.h>
#include <soc/stm32f7/pins.h>

constexpr stm32f7_gpio_pin_t BOARD_LD1 = {
	.port = STM32F7_GPIO_PORT_B,
	.number = 0u,
};

constexpr bool BOARD_LD1_ACTIVE_LOW = false;

constexpr stm32f7_gpio_pin_t BOARD_LD2 = {
	.port = STM32F7_GPIO_PORT_B,
	.number = 7u,
};

constexpr bool BOARD_LD2_ACTIVE_LOW = false;

constexpr stm32f7_gpio_pin_t BOARD_LD3 = {
	.port = STM32F7_GPIO_PORT_B,
	.number = 14u,
};

constexpr bool BOARD_LD3_ACTIVE_LOW = false;

/* ST-LINK virtual COM port. */
static struct stm32f7_usart_registers* const BOARD_UART =
	(struct stm32f7_usart_registers*)STM32F7_USART3_BASE;

constexpr stm32f7_gpio_pin_t BOARD_UART_TX = {
	.port = STM32F7_GPIO_PORT_D,
	.number = 8u,
};

constexpr uint8_t BOARD_UART_TX_AF = 7u;

constexpr stm32f7_gpio_pin_t BOARD_UART_RX = {
	.port = STM32F7_GPIO_PORT_D,
	.number = 9u,
};

constexpr uint8_t BOARD_UART_RX_AF = 7u;

/* Arduino D15 (SCL) and D14 (SDA) require pull-ups on the bus. */
static struct stm32f7_i2c_registers* const BOARD_I2C =
	(struct stm32f7_i2c_registers*)STM32F7_I2C1_BASE;

constexpr stm32f7_gpio_pin_t BOARD_I2C_SCL = {
	.port = STM32F7_GPIO_PORT_B,
	.number = 8u,
};

constexpr uint8_t BOARD_I2C_SCL_AF = 4u;

constexpr stm32f7_gpio_pin_t BOARD_I2C_SDA = {
	.port = STM32F7_GPIO_PORT_B,
	.number = 9u,
};

constexpr uint8_t BOARD_I2C_SDA_AF = 4u;
