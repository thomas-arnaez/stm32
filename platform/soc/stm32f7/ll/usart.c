#include <platform/assert.h>

#include <soc/stm32f7/registers/usart.h>
#include <soc/stm32f7/ll/usart.h>
#include <stdint.h>

uint32_t stm32f7_usart_ll_status(
	const stm32f7_usart_registers_t* usart) {
	ASSERT(usart != nullptr);
	return usart->isr;
}

void stm32f7_usart_ll_set_format(
	stm32f7_usart_registers_t* usart,
	stm32f7_usart_word_length_t word_length,
	stm32f7_usart_parity_t parity,
	stm32f7_usart_stop_bits_t stop_bits) {
	ASSERT(usart != nullptr);
	ASSERT((usart->cr1 & STM32F7_USART_CR1_UE) == 0u);

	ASSERT(word_length == STM32F7_USART_WORD_7 || 
		   word_length == STM32F7_USART_WORD_8 ||
		   word_length == STM32F7_USART_WORD_9);

    ASSERT(parity == STM32F7_USART_PARITY_NONE ||
           parity == STM32F7_USART_PARITY_EVEN ||
           parity == STM32F7_USART_PARITY_ODD);

    ASSERT(stop_bits == STM32F7_USART_STOP_BITS_1 ||
           stop_bits == STM32F7_USART_STOP_BITS_2);

	uint32_t cr1_bits = 0u;
	if (word_length == STM32F7_USART_WORD_9) {
		cr1_bits |= STM32F7_USART_CR1_M0;
	} else if (word_length == STM32F7_USART_WORD_7) {
		cr1_bits |= STM32F7_USART_CR1_M1;
	}

	if (parity != STM32F7_USART_PARITY_NONE) {
		cr1_bits |= STM32F7_USART_CR1_PCE;

        if (parity == STM32F7_USART_PARITY_ODD) {
            cr1_bits |= STM32F7_USART_CR1_PS;
        }
	}

	constexpr uint32_t cr1_mask =
		STM32F7_USART_CR1_M1  |
		STM32F7_USART_CR1_M0  |
		STM32F7_USART_CR1_PCE |
		STM32F7_USART_CR1_PS;

	const uint32_t cr2_bits = 
		stop_bits == STM32F7_USART_STOP_BITS_2
			? (2u << STM32F7_USART_CR2_STOP_SHIFT)
			: 0u;

	usart->cr1 = (usart->cr1 & ~cr1_mask) | cr1_bits;

	usart->cr2 =
		(usart->cr2 & ~STM32F7_USART_CR2_STOP_MASK) |
		cr2_bits;
}

void stm32f7_usart_ll_set_baud(
	stm32f7_usart_registers_t* usart,
	uint32_t clock_hz,
	uint32_t baud,
	stm32f7_usart_oversampling_t oversampling) {
	ASSERT(usart != nullptr);
	ASSERT(clock_hz != 0u);
	ASSERT(baud != 0u);

	ASSERT(oversampling == STM32F7_USART_OVERSAMPLING_16 || oversampling == STM32F7_USART_OVERSAMPLING_8);

	ASSERT((usart->cr1 & STM32F7_USART_CR1_UE) == 0u);

	uint32_t const cycles_per_bit =
		(uint32_t)(((uint64_t)clock_hz + baud / 2u) / baud);

	if (oversampling == STM32F7_USART_OVERSAMPLING_16) {
		ASSERT(cycles_per_bit >= 16u &&
			   cycles_per_bit <= 0xFFFFu);

		usart->cr1 &= ~STM32F7_USART_CR1_OVER8;
		usart->brr = cycles_per_bit;
	} else {
		ASSERT(cycles_per_bit >= 8u &&
			   cycles_per_bit <= 0x7FFFu);

		usart->cr1 |= STM32F7_USART_CR1_OVER8;

		usart->brr =
			((cycles_per_bit / 8u) << 4u) |
			(cycles_per_bit % 8u);
	}
}

void stm32f7_usart_ll_enable(
	stm32f7_usart_registers_t* usart,
	stm32f7_usart_direction_t direction) {
	ASSERT(usart != nullptr);
	ASSERT((usart->cr1 & STM32F7_USART_CR1_UE) == 0u);

	ASSERT(direction == STM32F7_USART_DIRECTION_TX ||
		   direction == STM32F7_USART_DIRECTION_RX ||
		   direction == STM32F7_USART_DIRECTION_TX_RX);

	constexpr uint32_t direction_mask =
		STM32F7_USART_CR1_TE |
		STM32F7_USART_CR1_RE;

	usart->cr1 =
		(usart->cr1 & ~direction_mask) |
		(uint32_t)direction;

	usart->cr1 |= STM32F7_USART_CR1_UE;
}

void stm32f7_usart_ll_disable(
	stm32f7_usart_registers_t* usart) {
	ASSERT(usart != nullptr);

	usart->cr1 &= ~STM32F7_USART_CR1_UE;
}

static uint32_t payload_mask(uint32_t cr1) {
	constexpr uint32_t word_mask =
		STM32F7_USART_CR1_M1 |
		STM32F7_USART_CR1_M0;

	const uint32_t length_bits = cr1 & word_mask;

	/* M1:M0 = 11 is reserved. */
	ASSERT(length_bits != word_mask);

	uint32_t bits = 8u;

	if (length_bits == STM32F7_USART_CR1_M0) {
		bits = 9u;
	} else if (length_bits == STM32F7_USART_CR1_M1) {
		bits = 7u;
	}

	if ((cr1 & STM32F7_USART_CR1_PCE) != 0u) {
		--bits;
	}

	return (1u << bits) - 1u;
}

bool stm32f7_usart_ll_try_write(
	stm32f7_usart_registers_t* usart,
	uint16_t data) {
	ASSERT(usart != nullptr);

	const uint32_t cr1 = usart->cr1;

	constexpr uint32_t enabled = 
		STM32F7_USART_CR1_UE |
		STM32F7_USART_CR1_TE;

	ASSERT((cr1 & enabled) == enabled);
	ASSERT(((uint32_t)data & ~payload_mask(cr1)) == 0u); 

	constexpr uint32_t ready =
		STM32F7_USART_ISR_TEACK |
		STM32F7_USART_ISR_TXE;

	const uint32_t status = usart->isr;

	if ((status & ready) != ready) {
		return false;
	}

	usart->tdr = data;
	return true;
}

bool stm32f7_usart_ll_try_read(
	stm32f7_usart_registers_t* usart,
	uint16_t* data) {
	ASSERT(usart != nullptr);
	ASSERT(data != nullptr);

	const uint32_t cr1 = usart->cr1;

	constexpr uint32_t enabled =
		STM32F7_USART_CR1_UE |
		STM32F7_USART_CR1_RE;

	ASSERT((cr1 & enabled) == enabled);

	constexpr uint32_t ready =
		STM32F7_USART_ISR_REACK |
		STM32F7_USART_ISR_RXNE;

	const uint32_t status = usart->isr;

	if ((status & ready) != ready) {
		return false;
	}

	*data = (uint16_t)(usart->rdr & payload_mask(cr1));
	return true;
}
