#pragma once

#include <stddef.h>
#include <stdint.h>

typedef struct stm32f7_dma_stream_registers {
	volatile uint32_t cr;
	volatile uint32_t ndtr;
	volatile uint32_t par;
	volatile uint32_t m0ar;
	volatile uint32_t m1ar;
	volatile uint32_t fcr;
} stm32f7_dma_stream_registers_t;

typedef struct stm32f7_dma_registers {
	volatile const uint32_t lisr;
	volatile const uint32_t hisr;
	volatile uint32_t lifcr;
	volatile uint32_t hifcr;
	stm32f7_dma_stream_registers_t stream[8];
} stm32f7_dma_registers_t;

static_assert(offsetof(stm32f7_dma_stream_registers_t, cr) == 0x00);
static_assert(offsetof(stm32f7_dma_stream_registers_t, ndtr) == 0x04);
static_assert(offsetof(stm32f7_dma_stream_registers_t, par) == 0x08);
static_assert(offsetof(stm32f7_dma_stream_registers_t, m0ar) == 0x0C);
static_assert(offsetof(stm32f7_dma_stream_registers_t, m1ar) == 0x10);
static_assert(offsetof(stm32f7_dma_stream_registers_t, fcr) == 0x14);
static_assert(sizeof(stm32f7_dma_stream_registers_t) == 0x18);

static_assert(offsetof(stm32f7_dma_registers_t, lisr) == 0x00);
static_assert(offsetof(stm32f7_dma_registers_t, hisr) == 0x04);
static_assert(offsetof(stm32f7_dma_registers_t, lifcr) == 0x08);
static_assert(offsetof(stm32f7_dma_registers_t, hifcr) == 0x0C);
static_assert(offsetof(stm32f7_dma_registers_t, stream) == 0x10);
static_assert(sizeof(stm32f7_dma_registers_t) == 0xD0);

constexpr uint8_t STM32F7_DMA_STREAM_COUNT = 8u;
constexpr uint8_t STM32F7_DMA_CHANNEL_MAX = 7u;

constexpr uint32_t STM32F7_DMA_SXCR_EN = 1u << 0;
constexpr uint32_t STM32F7_DMA_SXCR_DMEIE = 1u << 1;
constexpr uint32_t STM32F7_DMA_SXCR_TEIE = 1u << 2;
constexpr uint32_t STM32F7_DMA_SXCR_HTIE = 1u << 3;
constexpr uint32_t STM32F7_DMA_SXCR_TCIE = 1u << 4;
constexpr uint32_t STM32F7_DMA_SXCR_PFCTRL = 1u << 5;
constexpr uint32_t STM32F7_DMA_SXCR_DIR_SHIFT = 6u;
constexpr uint32_t STM32F7_DMA_SXCR_DIR_MASK = 0b11u << STM32F7_DMA_SXCR_DIR_SHIFT;
constexpr uint32_t STM32F7_DMA_SXCR_CIRC = 1u << 8;
constexpr uint32_t STM32F7_DMA_SXCR_PINC = 1u << 9;
constexpr uint32_t STM32F7_DMA_SXCR_MINC = 1u << 10;
constexpr uint32_t STM32F7_DMA_SXCR_PSIZE_SHIFT = 11u;
constexpr uint32_t STM32F7_DMA_SXCR_PSIZE_MASK = 0b11u << STM32F7_DMA_SXCR_PSIZE_SHIFT;
constexpr uint32_t STM32F7_DMA_SXCR_MSIZE_SHIFT = 13u;
constexpr uint32_t STM32F7_DMA_SXCR_MSIZE_MASK = 0b11u << STM32F7_DMA_SXCR_MSIZE_SHIFT;
constexpr uint32_t STM32F7_DMA_SXCR_PINCOS = 1u << 15;
constexpr uint32_t STM32F7_DMA_SXCR_PL_SHIFT = 16u;
constexpr uint32_t STM32F7_DMA_SXCR_PL_MASK = 0b11u << STM32F7_DMA_SXCR_PL_SHIFT;
constexpr uint32_t STM32F7_DMA_SXCR_DBM = 1u << 18;
constexpr uint32_t STM32F7_DMA_SXCR_CT = 1u << 19;
constexpr uint32_t STM32F7_DMA_SXCR_PBURST_SHIFT = 21u;
constexpr uint32_t STM32F7_DMA_SXCR_PBURST_MASK = 0b11u << STM32F7_DMA_SXCR_PBURST_SHIFT;
constexpr uint32_t STM32F7_DMA_SXCR_MBURST_SHIFT = 23u;
constexpr uint32_t STM32F7_DMA_SXCR_MBURST_MASK = 0b11u << STM32F7_DMA_SXCR_MBURST_SHIFT;
constexpr uint32_t STM32F7_DMA_SXCR_CHSEL_SHIFT = 25u;
constexpr uint32_t STM32F7_DMA_SXCR_CHSEL_MASK = 0b111u << STM32F7_DMA_SXCR_CHSEL_SHIFT;

constexpr uint32_t STM32F7_DMA_SXNDTR_NDT_MASK = 0xFFFFu;
constexpr size_t STM32F7_DMA_SXNDTR_NDT_MAX_ITEMS = STM32F7_DMA_SXNDTR_NDT_MASK;

constexpr uint32_t STM32F7_DMA_SXFCR_FTH_SHIFT = 0u;
constexpr uint32_t STM32F7_DMA_SXFCR_FTH_MASK = 0b11u << STM32F7_DMA_SXFCR_FTH_SHIFT;
constexpr uint32_t STM32F7_DMA_SXFCR_DMDIS = 1u << 2;
constexpr uint32_t STM32F7_DMA_SXFCR_FS_SHIFT = 3u;
constexpr uint32_t STM32F7_DMA_SXFCR_FS_MASK = 0b111u << STM32F7_DMA_SXFCR_FS_SHIFT;
constexpr uint32_t STM32F7_DMA_SXFCR_FEIE = 1u << 7;

/* Event bits relative to each stream's status-field offset. */
constexpr uint32_t STM32F7_DMA_ISR_FEIF = 1u << 0;
constexpr uint32_t STM32F7_DMA_ISR_DMEIF = 1u << 2;
constexpr uint32_t STM32F7_DMA_ISR_TEIF = 1u << 3;
constexpr uint32_t STM32F7_DMA_ISR_HTIF = 1u << 4;
constexpr uint32_t STM32F7_DMA_ISR_TCIF = 1u << 5;
