#pragma once

#include <stdint.h>

typedef struct stm32f7_i2c_registers {
	uint32_t cr1;
	uint32_t cr2;
	uint32_t oar1;
	uint32_t oar2;
	uint32_t timingr;
	uint32_t timeoutr;
	uint32_t isr;
	uint32_t icr;
	uint32_t pecr;
	uint32_t rxdr;
	uint32_t txdr;
} stm32f7_i2c_registers_t;
