#pragma once

#include <stdint.h>

constexpr uintptr_t STM32F7_GPIOA_BASE = 0x40020000u;
constexpr uintptr_t STM32F7_GPIOB_BASE = 0x40020400u;
constexpr uintptr_t STM32F7_GPIOC_BASE = 0x40020800u;
constexpr uintptr_t STM32F7_GPIOD_BASE = 0x40020C00u;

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
