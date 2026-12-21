#pragma once

#include <stdint.h>

constexpr uint32_t STM32F7_HSI_HZ = 16'000'000u;

/* STM32F756xx datasheet, Table 76: I2C analog filter delay, independent of bus mode. */
constexpr uint32_t STM32F7_I2C_AF_MIN_NS = 50u;
constexpr uint32_t STM32F7_I2C_AF_MAX_NS = 150u;

constexpr uintptr_t STM32F7_GPIOA_BASE = 0x40020000u;
constexpr uintptr_t STM32F7_GPIOB_BASE = 0x40020400u;
constexpr uintptr_t STM32F7_GPIOC_BASE = 0x40020800u;
constexpr uintptr_t STM32F7_GPIOD_BASE = 0x40020C00u;

constexpr uintptr_t STM32F7_I2C1_BASE = 0x40005400u;
constexpr uintptr_t STM32F7_I2C2_BASE = 0x40005800u;
constexpr uintptr_t STM32F7_I2C3_BASE = 0x40005C00u;
constexpr uintptr_t STM32F7_I2C4_BASE = 0x40006000u;

constexpr uintptr_t STM32F7_USART3_BASE = 0x40004800u; 

constexpr uintptr_t STM32F7_RCC_BASE   = 0x40023800u;

constexpr uintptr_t STM32F7_DMA1_BASE  = 0x40026000u;
constexpr uintptr_t STM32F7_DMA2_BASE  = 0x40026400u;

constexpr uint32_t STM32F7_RCC_AHB1ENR_GPIOAEN = 1u << 0;
constexpr uint32_t STM32F7_RCC_AHB1ENR_GPIOBEN = 1u << 1;
constexpr uint32_t STM32F7_RCC_AHB1ENR_GPIOCEN = 1u << 2;
constexpr uint32_t STM32F7_RCC_AHB1ENR_GPIODEN = 1u << 3;

constexpr uint32_t STM32F7_RCC_AHB1ENR_DMA1EN = 1u << 21;
constexpr uint32_t STM32F7_RCC_AHB1ENR_DMA2EN = 1u << 22;

constexpr uint32_t STM32F7_RCC_APB1ENR_USART3EN = 1u << 18u;

constexpr uint32_t STM32F7_RCC_APB1ENR_I2C1EN = 1u << 21u;
constexpr uint32_t STM32F7_RCC_APB1ENR_I2C2EN = 1u << 22u;
constexpr uint32_t STM32F7_RCC_APB1ENR_I2C3EN = 1u << 23u;
constexpr uint32_t STM32F7_RCC_APB1ENR_I2C4EN = 1u << 24u;
