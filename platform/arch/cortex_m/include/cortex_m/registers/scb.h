#pragma once

#include <stddef.h>
#include <stdint.h>

typedef struct cortex_m_scb_registers {
	volatile const uint32_t cpuid;
	volatile uint32_t icsr;
	volatile uint32_t vtor;
	volatile uint32_t aircr;
	volatile uint32_t scr;
	volatile uint32_t ccr;
	volatile uint32_t shpr1;
	volatile uint32_t shpr2;
	volatile uint32_t shpr3;
	volatile uint32_t shcsr;
	volatile uint32_t cfsr;
	volatile uint32_t mmfsr;
	volatile uint32_t bfsr;
	volatile uint32_t ufsr;
	volatile uint32_t hfsr;
	volatile uint32_t dfsr;
	volatile uint32_t mmfar;
	volatile uint32_t bfar;
	volatile uint32_t afsr;
} cortex_m_scb_registers_t;

constexpr uint32_t CORTEX_M_SCB_ICSR_VECTACTIVE_MASK 	= 0x1FF;
constexpr uint32_t CORTEX_M_SCB_ICSR_RETTOBASE 			= 1u << 11u;
constexpr uint32_t CORTEX_M_SCB_ICSR_VECTPENDING 		= 0x1FF << 12u;
constexpr uint32_t CORTEX_M_SCB_ICSR_ISRPENDING			= 1u << 22u;
constexpr uint32_t CORTEX_M_SCB_ICSR_PENDSTCLR			= 1u << 25u;
constexpr uint32_t CORTEX_M_SCB_ICSR_PENDSTSET			= 1u << 26u;
constexpr uint32_t CORTEX_M_SCB_ICSR_PENDSVCLR			= 1u << 27u;
constexpr uint32_t CORTEX_M_SCB_ICSR_PENDSVSET 			= 1u << 28u;
constexpr uint32_t CORTEX_M_SCB_ICSR_NMIPENDSET			= 1u << 31u;
