#pragma once

#include <stdint.h>

#include <soc/stm32f7/registers/i2c.h>

typedef struct stm32f7_i2c_config {
	bool analog_filter_enabled;
	/* Digital filter length in I2C kernel-clock periods (0 disables it). */
	uint8_t digital_filter;

	/* Raw TIMINGR field values. */
	uint8_t presc;  /* Timing prescaler */
	uint8_t sdadel; /* Data hold delay */
	uint8_t scldel; /* Data setup delay */
	uint8_t scll;   /* SCL low counter */
	uint8_t sclh;   /* SCL high counter */
} stm32f7_i2c_config_t;

void stm32f7_i2c_ll_enable(stm32f7_i2c_registers_t* i2c);
void stm32f7_i2c_ll_disable(stm32f7_i2c_registers_t* i2c);

/* Apply input filters and bus timing to a clocked I2C peripheral with CR1.PE = 0. */
void stm32f7_i2c_ll_configure(
	stm32f7_i2c_registers_t* i2c,
	const stm32f7_i2c_config_t* config);

void stm32f7_i2c_ll_set_interrupt_mask(
	stm32f7_i2c_registers_t* i2c,
	const uint32_t interrupt_mask);
