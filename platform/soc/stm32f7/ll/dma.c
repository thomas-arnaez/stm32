#include <soc/stm32f7/ll/dma.h>
#include <soc/stm32f7/ll/clock.h>
#include <soc/stm32f7/registers.h>

static volatile stm32f7_dma_registers_t *controller_registers(stm32f7_dma_controller_t controller) {
	switch (controller) {
	case STM32F7_DMA_CONTROLLER_1:
		return (volatile stm32f7_dma_registers_t *)(uintptr_t)STM32F7_DMA1_BASE;
	case STM32F7_DMA_CONTROLLER_2:
		return (volatile stm32f7_dma_registers_t *)(uintptr_t)STM32F7_DMA2_BASE;
	default:
		return nullptr;
	}
}

static uint32_t controller_clock_mask(stm32f7_dma_controller_t controller) {
	switch (controller) {
	case STM32F7_DMA_CONTROLLER_1:
		return STM32F7_RCC_AHB1ENR_DMA1EN;
	case STM32F7_DMA_CONTROLLER_2:
		return STM32F7_RCC_AHB1ENR_DMA2EN;
	default:
		return 0u;
	}
}

static volatile stm32f7_dma_stream_registers_t *stream_registers(stm32f7_dma_stream_t stream) {
	volatile stm32f7_dma_registers_t *const controller = controller_registers(stream.controller);

	if ((controller == nullptr) || (stream.index >= STM32F7_DMA_STREAM_COUNT)) {
		return nullptr;
	}

	return &controller->stream[stream.index];
}

static bool config_is_valid(const stm32f7_dma_stream_config_t *config) { return (config != nullptr) && (config->channel <= STM32F7_DMA_CHANNEL_MAX) && (config->direction <= STM32F7_DMA_DIRECTION_MEMORY_TO_MEMORY) &&
		   (config->peripheral_width <= STM32F7_DMA_WIDTH_WORD) &&
		   (config->memory_width <= STM32F7_DMA_WIDTH_WORD) &&
		   (config->priority <= STM32F7_DMA_PRIORITY_VERY_HIGH) &&
		   (config->peripheral_burst <= STM32F7_DMA_BURST_INCREMENT_16) &&
		   (config->memory_burst <= STM32F7_DMA_BURST_INCREMENT_16) &&
		   (config->fifo_threshold <= STM32F7_DMA_FIFO_THRESHOLD_FULL) &&
		   (config->initial_memory_target <= STM32F7_DMA_MEMORY_TARGET_1);
}

static uint32_t event_register_shift(uint8_t stream_index) {
	static const uint8_t shifts[] = {0u, 6u, 16u, 22u};
	return shifts[stream_index % 4u];
}

static uint32_t raw_event_mask(stm32f7_dma_events_t events) {
	uint32_t mask = 0u;

	if ((events & STM32F7_DMA_EVENT_FIFO_ERROR) != 0u) {
		mask |= STM32F7_DMA_ISR_FEIF;
	}
	if ((events & STM32F7_DMA_EVENT_DIRECT_MODE_ERROR) != 0u) {
		mask |= STM32F7_DMA_ISR_DMEIF;
	}
	if ((events & STM32F7_DMA_EVENT_TRANSFER_ERROR) != 0u) {
		mask |= STM32F7_DMA_ISR_TEIF;
	}
	if ((events & STM32F7_DMA_EVENT_HALF_TRANSFER) != 0u) {
		mask |= STM32F7_DMA_ISR_HTIF;
	}
	if ((events & STM32F7_DMA_EVENT_TRANSFER_COMPLETE) != 0u) {
		mask |= STM32F7_DMA_ISR_TCIF;
	}

	return mask;
}

bool stm32f7_dma_ll_enable_clock(stm32f7_dma_controller_t controller) {
	return stm32f7_clock_ll_enable(STM32F7_CLOCK_BUS_AHB1, controller_clock_mask(controller));
}

bool stm32f7_dma_ll_disable_clock(stm32f7_dma_controller_t controller) {
	return stm32f7_clock_ll_disable(STM32F7_CLOCK_BUS_AHB1, controller_clock_mask(controller));
}

bool stm32f7_dma_ll_configure(stm32f7_dma_stream_t stream, const stm32f7_dma_stream_config_t *config) {
	volatile stm32f7_dma_stream_registers_t *const registers = stream_registers(stream);

	if ((registers == nullptr) || !config_is_valid(config) || ((registers->cr & STM32F7_DMA_SXCR_EN) != 0u)) {
		return false;
	}

	uint32_t cr = ((uint32_t)config->channel << STM32F7_DMA_SXCR_CHSEL_SHIFT) |
				  ((uint32_t)config->direction << STM32F7_DMA_SXCR_DIR_SHIFT) |
				  ((uint32_t)config->peripheral_width << STM32F7_DMA_SXCR_PSIZE_SHIFT) |
				  ((uint32_t)config->memory_width << STM32F7_DMA_SXCR_MSIZE_SHIFT) |
				  ((uint32_t)config->priority << STM32F7_DMA_SXCR_PL_SHIFT) |
				  ((uint32_t)config->peripheral_burst << STM32F7_DMA_SXCR_PBURST_SHIFT) |
				  ((uint32_t)config->memory_burst << STM32F7_DMA_SXCR_MBURST_SHIFT);

	if (config->peripheral_increment) {
		cr |= STM32F7_DMA_SXCR_PINC;
	}
	if (config->memory_increment) {
		cr |= STM32F7_DMA_SXCR_MINC;
	}
	if (config->circular) {
		cr |= STM32F7_DMA_SXCR_CIRC;
	}
	if (config->peripheral_flow_control) {
		cr |= STM32F7_DMA_SXCR_PFCTRL;
	}
	if (config->peripheral_increment_offset_32_bits) {
		cr |= STM32F7_DMA_SXCR_PINCOS;
	}
	if (config->double_buffer) {
		cr |= STM32F7_DMA_SXCR_DBM;
	}
	if (config->initial_memory_target == STM32F7_DMA_MEMORY_TARGET_1) {
		cr |= STM32F7_DMA_SXCR_CT;
	}
	if (config->direct_mode_error_interrupt) {
		cr |= STM32F7_DMA_SXCR_DMEIE;
	}
	if (config->transfer_error_interrupt) {
		cr |= STM32F7_DMA_SXCR_TEIE;
	}
	if (config->half_transfer_interrupt) {
		cr |= STM32F7_DMA_SXCR_HTIE;
	}
	if (config->transfer_complete_interrupt) {
		cr |= STM32F7_DMA_SXCR_TCIE;
	}

	uint32_t fcr = (uint32_t)config->fifo_threshold << STM32F7_DMA_SXFCR_FTH_SHIFT;

	if (!config->direct_mode) {
		fcr |= STM32F7_DMA_SXFCR_DMDIS;
	}
	if (config->fifo_error_interrupt) {
		fcr |= STM32F7_DMA_SXFCR_FEIE;
	}

	registers->cr = cr;
	registers->fcr = fcr;
	return true;
}

bool stm32f7_dma_ll_set_addresses(stm32f7_dma_stream_t stream, uintptr_t peripheral_address,
								  uintptr_t memory0_address, uintptr_t memory1_address) {
	volatile stm32f7_dma_stream_registers_t *const registers = stream_registers(stream);

	if ((registers == nullptr) || ((registers->cr & STM32F7_DMA_SXCR_EN) != 0u)) {
		return false;
	}

	registers->par = (uint32_t)peripheral_address;
	registers->m0ar = (uint32_t)memory0_address;
	registers->m1ar = (uint32_t)memory1_address;
	return true;
}

bool stm32f7_dma_ll_set_item_count(stm32f7_dma_stream_t stream, size_t item_count) {
	volatile stm32f7_dma_stream_registers_t *const registers = stream_registers(stream);

	if ((registers == nullptr) || ((registers->cr & STM32F7_DMA_SXCR_EN) != 0u) || (item_count == 0u) ||
		(item_count > STM32F7_DMA_SXNDTR_NDT_MAX_ITEMS)) {
		return false;
	}

	registers->ndtr = (uint32_t)item_count;
	return true;
}

bool stm32f7_dma_ll_enable(stm32f7_dma_stream_t stream) {
	volatile stm32f7_dma_stream_registers_t *const registers = stream_registers(stream);

	if (registers == nullptr) {
		return false;
	}

	registers->cr |= STM32F7_DMA_SXCR_EN;
	return (registers->cr & STM32F7_DMA_SXCR_EN) != 0u;
}

bool stm32f7_dma_ll_disable(stm32f7_dma_stream_t stream) {
	volatile stm32f7_dma_stream_registers_t *const registers = stream_registers(stream);

	if (registers == nullptr) {
		return false;
	}

	registers->cr &= ~STM32F7_DMA_SXCR_EN;

	constexpr uint32_t DISABLE_ITERATION_LIMIT = 1024u;

	for (uint32_t i = 0u; i < DISABLE_ITERATION_LIMIT; ++i) {
		if ((registers->cr & STM32F7_DMA_SXCR_EN) == 0u) {
			return true;
		}
	}

	return false;
}

bool stm32f7_dma_ll_is_enabled(stm32f7_dma_stream_t stream) {
	volatile stm32f7_dma_stream_registers_t *const registers = stream_registers(stream);

	return (registers != nullptr) && ((registers->cr & STM32F7_DMA_SXCR_EN) != 0u);
}

size_t stm32f7_dma_ll_remaining_items(stm32f7_dma_stream_t stream) {
	volatile stm32f7_dma_stream_registers_t *const registers = stream_registers(stream);

	return registers == nullptr ? 0u : (size_t)(registers->ndtr & STM32F7_DMA_SXNDTR_NDT_MASK);
}

stm32f7_dma_memory_target_t stm32f7_dma_ll_current_memory_target(stm32f7_dma_stream_t stream) {
	volatile stm32f7_dma_stream_registers_t *const registers = stream_registers(stream);

	if ((registers != nullptr) && ((registers->cr & STM32F7_DMA_SXCR_CT) != 0u)) {
		return STM32F7_DMA_MEMORY_TARGET_1;
	}

	return STM32F7_DMA_MEMORY_TARGET_0;
}

stm32f7_dma_events_t stm32f7_dma_ll_events(stm32f7_dma_stream_t stream) {
	volatile stm32f7_dma_registers_t *const controller = controller_registers(stream.controller);

	if ((controller == nullptr) || (stream.index >= STM32F7_DMA_STREAM_COUNT)) {
		return 0u;
	}

	const uint32_t status = stream.index < 4u ? controller->lisr : controller->hisr;
	const uint32_t raw_events = status >> event_register_shift(stream.index);
	stm32f7_dma_events_t events = 0u;

	if ((raw_events & STM32F7_DMA_ISR_FEIF) != 0u) {
		events |= STM32F7_DMA_EVENT_FIFO_ERROR;
	}
	if ((raw_events & STM32F7_DMA_ISR_DMEIF) != 0u) {
		events |= STM32F7_DMA_EVENT_DIRECT_MODE_ERROR;
	}
	if ((raw_events & STM32F7_DMA_ISR_TEIF) != 0u) {
		events |= STM32F7_DMA_EVENT_TRANSFER_ERROR;
	}
	if ((raw_events & STM32F7_DMA_ISR_HTIF) != 0u) {
		events |= STM32F7_DMA_EVENT_HALF_TRANSFER;
	}
	if ((raw_events & STM32F7_DMA_ISR_TCIF) != 0u) {
		events |= STM32F7_DMA_EVENT_TRANSFER_COMPLETE;
	}

	return events;
}

bool stm32f7_dma_ll_clear_events(stm32f7_dma_stream_t stream, stm32f7_dma_events_t events) {
	volatile stm32f7_dma_registers_t *const controller = controller_registers(stream.controller);

	if ((controller == nullptr) || (stream.index >= STM32F7_DMA_STREAM_COUNT) ||
		((events & ~STM32F7_DMA_EVENT_ALL) != 0u)) {
		return false;
	}

	const uint32_t clear_mask = raw_event_mask(events) << event_register_shift(stream.index);

	if (stream.index < 4u) {
		controller->lifcr = clear_mask;
	} else {
		controller->hifcr = clear_mask;
	}

	return true;
}
