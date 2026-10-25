#pragma once

#include <stddef.h>
#include <stdint.h>

typedef struct stm32f7_usart_registers {
	volatile uint32_t cr1;
	volatile uint32_t cr2;
	volatile uint32_t cr3;
	volatile uint32_t brr;
	volatile uint32_t gtpr;
	volatile uint32_t rtor;
	volatile uint32_t rqr;
	volatile const uint32_t isr;
	volatile uint32_t icr;
	volatile const uint32_t rdr;
	volatile uint32_t tdr;
} stm32f7_usart_registers_t;

static_assert(offsetof(stm32f7_usart_registers_t, cr1)  == 0x00);
static_assert(offsetof(stm32f7_usart_registers_t, cr2)  == 0x04);
static_assert(offsetof(stm32f7_usart_registers_t, cr3)  == 0x08);
static_assert(offsetof(stm32f7_usart_registers_t, brr)  == 0x0C);
static_assert(offsetof(stm32f7_usart_registers_t, gtpr) == 0x10);
static_assert(offsetof(stm32f7_usart_registers_t, rtor) == 0x14);
static_assert(offsetof(stm32f7_usart_registers_t, rqr)  == 0x18);
static_assert(offsetof(stm32f7_usart_registers_t, isr)  == 0x1C);
static_assert(offsetof(stm32f7_usart_registers_t, icr)  == 0x20);
static_assert(offsetof(stm32f7_usart_registers_t, rdr)  == 0x24);
static_assert(offsetof(stm32f7_usart_registers_t, tdr)  == 0x28);
static_assert(sizeof(stm32f7_usart_registers_t) == 0x2C);

constexpr uint32_t STM32F7_USART_CR1_UE 	= 1u << 0u;
constexpr uint32_t STM32F7_USART_CR1_RE 	= 1u << 2u;
constexpr uint32_t STM32F7_USART_CR1_TE 	= 1u << 3u;
constexpr uint32_t STM32F7_USART_CR1_PS		= 1u << 9u;
constexpr uint32_t STM32F7_USART_CR1_PCE	= 1u << 10u;
constexpr uint32_t STM32F7_USART_CR1_M0		= 1u << 12u;
constexpr uint32_t STM32F7_USART_CR1_OVER8  = 1u << 15u;
constexpr uint32_t STM32F7_USART_CR1_M1		= 1u << 28u;

constexpr uint32_t STM32F7_USART_CR2_STOP_SHIFT = 12u;
constexpr uint32_t STM32F7_USART_CR2_STOP_MASK = 3u << STM32F7_USART_CR2_STOP_SHIFT;

constexpr uint32_t STM32F7_USART_CR3_DMAR = 1u << 6u;
constexpr uint32_t STM32F7_USART_CR3_DMAT = 1u << 7u;

constexpr uint32_t STM32F7_USART_ISR_PE    = 1u << 0u;
constexpr uint32_t STM32F7_USART_ISR_FE    = 1u << 1u;
constexpr uint32_t STM32F7_USART_ISR_NF    = 1u << 2u;
constexpr uint32_t STM32F7_USART_ISR_ORE   = 1u << 3u;
constexpr uint32_t STM32F7_USART_ISR_IDLE  = 1u << 4u;
constexpr uint32_t STM32F7_USART_ISR_RXNE  = 1u << 5u;
constexpr uint32_t STM32F7_USART_ISR_TC    = 1u << 6u;
constexpr uint32_t STM32F7_USART_ISR_TXE   = 1u << 7u;
constexpr uint32_t STM32F7_USART_ISR_LBDF  = 1u << 8u;
constexpr uint32_t STM32F7_USART_ISR_CTSIF = 1u << 9u;
constexpr uint32_t STM32F7_USART_ISR_CTS   = 1u << 10u;
constexpr uint32_t STM32F7_USART_ISR_RTOF  = 1u << 11u;
constexpr uint32_t STM32F7_USART_ISR_EOBF  = 1u << 12u;
constexpr uint32_t STM32F7_USART_ISR_ABRE  = 1u << 14u;
constexpr uint32_t STM32F7_USART_ISR_ABRF  = 1u << 15u;
constexpr uint32_t STM32F7_USART_ISR_BUSY  = 1u << 16u;
constexpr uint32_t STM32F7_USART_ISR_CMF   = 1u << 17u;
constexpr uint32_t STM32F7_USART_ISR_SBKF  = 1u << 18u;
constexpr uint32_t STM32F7_USART_ISR_RWU   = 1u << 19u;
constexpr uint32_t STM32F7_USART_ISR_WUF   = 1u << 20u;
constexpr uint32_t STM32F7_USART_ISR_TEACK = 1u << 21u;
constexpr uint32_t STM32F7_USART_ISR_REACK = 1u << 22u;

constexpr uint32_t STM32F7_USART_ICR_PECF   = 1u << 0u;
constexpr uint32_t STM32F7_USART_ICR_FECF   = 1u << 1u;
constexpr uint32_t STM32F7_USART_ICR_NCF    = 1u << 2u;
constexpr uint32_t STM32F7_USART_ICR_ORECF  = 1u << 3u;
constexpr uint32_t STM32F7_USART_ICR_IDLECF = 1u << 4u;
constexpr uint32_t STM32F7_USART_ICR_TCCF   = 1u << 6u;
constexpr uint32_t STM32F7_USART_ICR_LBDCF  = 1u << 8u;
constexpr uint32_t STM32F7_USART_ICR_CTSCF  = 1u << 9u;
constexpr uint32_t STM32F7_USART_ICR_RTOCF  = 1u << 11u;
constexpr uint32_t STM32F7_USART_ICR_EOBCF  = 1u << 12u;
constexpr uint32_t STM32F7_USART_ICR_CMCF   = 1u << 17u;
