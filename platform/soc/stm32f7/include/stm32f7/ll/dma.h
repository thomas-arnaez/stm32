#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum : uint8_t {
	STM32F7_DMA_CONTROLLER_1,
	STM32F7_DMA_CONTROLLER_2,
} stm32f7_dma_controller_t;

typedef struct {
	stm32f7_dma_controller_t controller;
	uint8_t index;
} stm32f7_dma_stream_t;

typedef enum : uint8_t {
	STM32F7_DMA_DIRECTION_PERIPHERAL_TO_MEMORY,
	STM32F7_DMA_DIRECTION_MEMORY_TO_PERIPHERAL,
	STM32F7_DMA_DIRECTION_MEMORY_TO_MEMORY,
} stm32f7_dma_direction_t;

typedef enum : uint8_t {
	STM32F7_DMA_WIDTH_BYTE,
	STM32F7_DMA_WIDTH_HALF_WORD,
	STM32F7_DMA_WIDTH_WORD,
} stm32f7_dma_width_t;

typedef enum : uint8_t {
	STM32F7_DMA_PRIORITY_LOW,
	STM32F7_DMA_PRIORITY_MEDIUM,
	STM32F7_DMA_PRIORITY_HIGH,
	STM32F7_DMA_PRIORITY_VERY_HIGH,
} stm32f7_dma_priority_t;

typedef enum : uint8_t {
	STM32F7_DMA_BURST_SINGLE,
	STM32F7_DMA_BURST_INCREMENT_4,
	STM32F7_DMA_BURST_INCREMENT_8,
	STM32F7_DMA_BURST_INCREMENT_16,
} stm32f7_dma_burst_t;

typedef enum : uint8_t {
	STM32F7_DMA_FIFO_THRESHOLD_QUARTER,
	STM32F7_DMA_FIFO_THRESHOLD_HALF,
	STM32F7_DMA_FIFO_THRESHOLD_THREE_QUARTERS,
	STM32F7_DMA_FIFO_THRESHOLD_FULL,
} stm32f7_dma_fifo_threshold_t;

typedef enum : uint8_t {
	STM32F7_DMA_MEMORY_TARGET_0,
	STM32F7_DMA_MEMORY_TARGET_1,
} stm32f7_dma_memory_target_t;

typedef struct {
	uint8_t channel;
	stm32f7_dma_direction_t direction;
	stm32f7_dma_width_t peripheral_width;
	stm32f7_dma_width_t memory_width;
	stm32f7_dma_priority_t priority;
	stm32f7_dma_burst_t peripheral_burst;
	stm32f7_dma_burst_t memory_burst;
	stm32f7_dma_fifo_threshold_t fifo_threshold;
	stm32f7_dma_memory_target_t initial_memory_target;
	bool peripheral_increment;
	bool memory_increment;
	bool circular;
	bool peripheral_flow_control;
	bool peripheral_increment_offset_32_bits;
	bool double_buffer;
	bool direct_mode;
	bool fifo_error_interrupt;
	bool direct_mode_error_interrupt;
	bool transfer_error_interrupt;
	bool half_transfer_interrupt;
	bool transfer_complete_interrupt;
} stm32f7_dma_stream_config_t;

typedef uint32_t stm32f7_dma_events_t;

enum {
	STM32F7_DMA_EVENT_FIFO_ERROR = 1u << 0,
	STM32F7_DMA_EVENT_DIRECT_MODE_ERROR = 1u << 1,
	STM32F7_DMA_EVENT_TRANSFER_ERROR = 1u << 2,
	STM32F7_DMA_EVENT_HALF_TRANSFER = 1u << 3,
	STM32F7_DMA_EVENT_TRANSFER_COMPLETE = 1u << 4,
	STM32F7_DMA_EVENT_ALL = (1u << 5) - 1u,
};

/* Clock the controller before stream access. Stop all streams before gating it off. */
bool stm32f7_dma_ll_enable_clock(stm32f7_dma_controller_t controller);
bool stm32f7_dma_ll_disable_clock(stm32f7_dma_controller_t controller);

/* Setup returns false without writing while EN is set. Counts are 1..65535 items. */
bool stm32f7_dma_ll_configure(stm32f7_dma_stream_t stream, const stm32f7_dma_stream_config_t *config);
bool stm32f7_dma_ll_set_addresses(stm32f7_dma_stream_t stream, uintptr_t peripheral_address,
								  uintptr_t memory0_address, uintptr_t memory1_address);
bool stm32f7_dma_ll_set_item_count(stm32f7_dma_stream_t stream, size_t item_count);

bool stm32f7_dma_ll_enable(stm32f7_dma_stream_t stream);
/* Disable checks EN once. On false, recheck is_enabled() before reusing buffers. */
bool stm32f7_dma_ll_disable(stm32f7_dma_stream_t stream);
bool stm32f7_dma_ll_is_enabled(stm32f7_dma_stream_t stream);

size_t stm32f7_dma_ll_remaining_items(stm32f7_dma_stream_t stream);
stm32f7_dma_memory_target_t stm32f7_dma_ll_current_memory_target(stm32f7_dma_stream_t stream);
stm32f7_dma_events_t stm32f7_dma_ll_events(stm32f7_dma_stream_t stream);
void stm32f7_dma_ll_clear_events(stm32f7_dma_stream_t stream, stm32f7_dma_events_t events);
