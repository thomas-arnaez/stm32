#pragma once

#include <soc/stm32f7/pins.h>

#include <stdint.h>

typedef enum : uint8_t {
	STM32F7_GPIO_MODE_INPUT			= 0u,
	STM32F7_GPIO_MODE_GP_OUTPUT		= 1u,
	STM32F7_GPIO_MODE_AF			= 2u,
	STM32F7_GPIO_MODE_ANALOG		= 3u
} stm32f7_gpio_mode_t;

typedef enum : uint8_t {
	STM32F7_GPIO_OUTPUT_TYPE_PUSH_PULL		= 0u,
	STM32F7_GPIO_OUTPUT_TYPE_OPEN_DRAIN		= 1u
} stm32f7_gpio_output_type_t;

typedef enum : uint8_t {
	STM32F7_GPIO_OUTPUT_SPEED_LOW			= 0u,
	STM32F7_GPIO_OUTPUT_SPEED_MEDIUM		= 1u,
	STM32F7_GPIO_OUTPUT_SPEED_HIGH			= 2u,
	STM32F7_GPIO_OUTPUT_SPEED_VERY_HIGH		= 3u
} stm32f7_gpio_output_speed_t;

typedef enum : uint8_t {
	STM32F7_GPIO_PULL_NONE					= 0u,
	STM32F7_GPIO_PULL_UP					= 1u,
	STM32F7_GPIO_PULL_DOWN					= 2u,
} stm32f7_gpio_pull_t;

typedef struct stm32f7_gpio_config {
	stm32f7_gpio_mode_t mode;
	stm32f7_gpio_output_type_t output_type;
	stm32f7_gpio_output_speed_t speed;
	stm32f7_gpio_pull_t pull;
	uint8_t alternate;
} stm32f7_gpio_config_t;

bool stm32f7_gpio_ll_enable_clock(stm32f7_gpio_port_id_t port);

/* Pin operations require the port clock. Only AF mode uses alternate (0..15). */
void stm32f7_gpio_ll_configure(
	stm32f7_gpio_pin_t pin,
	const stm32f7_gpio_config_t* config);

/* Write the output latch; read the sampled pin level. */
void stm32f7_gpio_ll_write(stm32f7_gpio_pin_t pin, bool high);
bool stm32f7_gpio_ll_read(stm32f7_gpio_pin_t pin);

/* Toggle reads ODR then writes BSRR. Serialize writers to the same pin. */
void stm32f7_gpio_ll_toggle(stm32f7_gpio_pin_t pin);
