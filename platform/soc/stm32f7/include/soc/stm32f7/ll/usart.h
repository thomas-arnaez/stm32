#pragma once

#include <stdint.h>

#include <soc/stm32f7/registers/usart.h>

typedef enum : uint8_t {
	STM32F7_USART_OVERSAMPLING_16,
	STM32F7_USART_OVERSAMPLING_8
} stm32f7_usart_oversampling_t;

typedef enum : uint8_t {
	STM32F7_USART_WORD_7,
	STM32F7_USART_WORD_8,
	STM32F7_USART_WORD_9
} stm32f7_usart_word_length_t;

typedef enum : uint8_t {
	STM32F7_USART_PARITY_NONE,
	STM32F7_USART_PARITY_EVEN,
	STM32F7_USART_PARITY_ODD
} stm32f7_usart_parity_t;

typedef enum : uint8_t {
	STM32F7_USART_STOP_BITS_1,
	STM32F7_USART_STOP_BITS_2
} stm32f7_usart_stop_bits_t;

typedef enum : uint8_t {
	STM32F7_USART_DIRECTION_TX = STM32F7_USART_CR1_TE,
	STM32F7_USART_DIRECTION_RX = STM32F7_USART_CR1_RE,
	STM32F7_USART_DIRECTION_TX_RX = STM32F7_USART_CR1_TE | STM32F7_USART_CR1_RE
} stm32f7_usart_direction_t;

/*
 * Configure baud generation.
 *
 */
void stm32f7_usart_ll_set_baud(
	stm32f7_usart_registers_t* usart,
	uint32_t clock_hz,
	uint32_t baud,
	stm32f7_usart_oversampling_t oversampling
);

/*
 * Configure word length, parity and stop bits.
 * Word length include parity when enabled.
 * Requires a valid, clocked USART with CR1.UE = 0.
 */
void stm32f7_usart_ll_set_format(
	stm32f7_usart_registers_t* usart,
	stm32f7_usart_word_length_t word_length,
	stm32f7_usart_parity_t parity,
	stm32f7_usart_stop_bits_t stop_bits);

/*
 * Select TX/RX and request USART enable.
 * Requires a valid, clocked, configured USART with CR1.UE == 0.
 * Readiness is reported separately trhough TEACK/REACK.
 */
void stm32f7_usart_ll_enable(
	stm32f7_usart_registers_t* usart,
	stm32f7_usart_direction_t direction);

/* Request immediate USART disable. */
void stm32f7_usart_ll_disable(
	stm32f7_usart_registers_t* usart);

bool stm32f7_usart_ll_try_write(
	stm32f7_usart_registers_t* usart,
	uint16_t data);

bool stm32f7_usart_ll_try_read(
	stm32f7_usart_registers_t* usart,
	uint16_t* data);

uint32_t stm32f7_usart_ll_status(
	stm32f7_usart_registers_t const* usart);
