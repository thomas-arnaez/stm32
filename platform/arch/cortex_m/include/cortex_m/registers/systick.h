#pragma once

#include <stddef.h>
#include <stdint.h>

typedef struct cortex_m_systick_registers {
	volatile uint32_t csr;
	volatile uint32_t rvr;
	volatile uint32_t cvr;
	volatile uint32_t calib;
} cortex_m_systick_registers_t;

static_assert(offsetof(cortex_m_systick_registers_t, csr) == 0x00);
static_assert(offsetof(cortex_m_systick_registers_t, rvr) == 0x04);
static_assert(offsetof(cortex_m_systick_registers_t, cvr) == 0x08);
static_assert(offsetof(cortex_m_systick_registers_t, calib) == 0x0C);

static_assert(sizeof(cortex_m_systick_registers_t) == 0x10);

constexpr uint32_t CORTEX_M_SYSTICK_CSR_ENABLE  		= 1u << 0u;
constexpr uint32_t CORTEX_M_SYSTICK_CSR_TICKINT 		= 1u << 1u;
constexpr uint32_t CORTEX_M_SYSTICK_CSR_CLK_SOURCE		= 1u << 2u;
constexpr uint32_t CORTEX_M_SYSTICK_CSR_CLK_COUNTFLAG	= 1u << 16u;
