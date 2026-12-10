#pragma once

#include "i2c.h"

typedef struct {
	stm32f7_i2c_mode_t mode;
	uint32_t kernel_hz;
	uint32_t scl_max_hz;
	uint32_t rise_max_ns;
	uint32_t fall_max_ns;
	bool analog_filter_enabled;		
	uint8_t digital_filter;
} stm32f7_i2c_timing_request_t;

typedef enum {
	STM32F7_I2C_TIMING_OK,
	STM32F7_I2C_TIMING_INVALID_REQUEST,
	STM32F7_I2C_TIMING_NO_SOLUTION
} stm32f7_i2c_timing_status_t;

stm32f7_i2c_timing_status_t stm32f7_i2c_calculate_timing(
		const stm32f7_i2c_timing_request_t* request,
		stm32f7_i2c_config_t* out);
