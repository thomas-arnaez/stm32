#pragma once

#include <soc/stm32f7/ll/i2c.h>

#include <stdint.h>

typedef enum stm32f7_i2c_mode {
	STM32F7_I2C_MODE_STANDARD,
	STM32F7_I2C_MODE_FAST,
	STM32F7_I2C_MODE_FAST_PLUS
} stm32f7_i2c_mode_t;

typedef struct {
	stm32f7_i2c_mode_t mode;
	uint32_t kernel_hz;
	uint32_t scl_max_hz;
	uint32_t rise_max_ns;
	uint32_t fall_max_ns;
	bool analog_filter_enabled;
	uint8_t digital_filter;
} stm32f7_i2c_timing_request_t;

/* No hardware access. Invalid requests assert; no fit returns false with *out unchanged. */
bool stm32f7_i2c_calculate_timing(
	const stm32f7_i2c_timing_request_t* request,
	stm32f7_i2c_config_t* out);
