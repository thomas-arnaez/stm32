#pragma once

#include <stddef.h>
#include <stdint.h>

typedef enum stm32f7_i2c_mode {
	STM32F7_I2C_MODE_STANDARD,
	STM32F7_I2C_MODE_FAST,
	STM32F7_I2C_MODE_FAST_PLUS
} stm32f7_i2c_mode_t;

typedef struct stm32f7_i2c_registers {
	volatile uint32_t cr1;
	volatile uint32_t cr2;
	volatile uint32_t oar1;
	volatile uint32_t oar2;
	volatile uint32_t timingr;
	volatile uint32_t timeoutr;
	volatile uint32_t isr;
	volatile uint32_t icr;
	volatile const uint32_t pecr;
	volatile const uint32_t rxdr;
	volatile uint32_t txdr;
} stm32f7_i2c_registers_t;

static_assert(offsetof(stm32f7_i2c_registers_t, cr1) == 0x00);
static_assert(offsetof(stm32f7_i2c_registers_t, cr2) == 0x04);
static_assert(offsetof(stm32f7_i2c_registers_t, oar1) == 0x08);
static_assert(offsetof(stm32f7_i2c_registers_t, oar2) == 0x0C);
static_assert(offsetof(stm32f7_i2c_registers_t, timingr) == 0x10);
static_assert(offsetof(stm32f7_i2c_registers_t, timeoutr) == 0x14);
static_assert(offsetof(stm32f7_i2c_registers_t, isr) == 0x18);
static_assert(offsetof(stm32f7_i2c_registers_t, icr) == 0x1C);
static_assert(offsetof(stm32f7_i2c_registers_t, pecr) == 0x20);
static_assert(offsetof(stm32f7_i2c_registers_t, rxdr) == 0x24);
static_assert(offsetof(stm32f7_i2c_registers_t, txdr) == 0x28);
static_assert(sizeof(stm32f7_i2c_registers_t) == 0x2C);

constexpr uint32_t STM32F7_I2C_CR1_PE = 1u << 0u;
constexpr uint32_t STM32F7_I2C_CR1_TXIE = 1u << 1u;
constexpr uint32_t STM32F7_I2C_CR1_RXIE = 1u << 2u;
constexpr uint32_t STM32F7_I2C_CR1_ADDRIE = 1u << 3u;
constexpr uint32_t STM32F7_I2C_CR1_NACKIE = 1u << 4u;
constexpr uint32_t STM32F7_I2C_CR1_STOPIE = 1u << 5u;
constexpr uint32_t STM32F7_I2C_CR1_TCIE = 1u << 6u;
constexpr uint32_t STM32F7_I2C_CR1_ERRIE = 1u << 7u;
constexpr uint32_t STM32F7_I2C_CR1_INTERRUPT_ENABLE_MASK =
	STM32F7_I2C_CR1_TXIE | STM32F7_I2C_CR1_RXIE | STM32F7_I2C_CR1_ADDRIE |
	STM32F7_I2C_CR1_NACKIE | STM32F7_I2C_CR1_STOPIE | STM32F7_I2C_CR1_TCIE |
	STM32F7_I2C_CR1_ERRIE;
constexpr uint32_t STM32F7_I2C_CR1_DNF_SHIFT = 8u;
constexpr uint32_t STM32F7_I2C_CR1_DNF_MASK = 0xFu << STM32F7_I2C_CR1_DNF_SHIFT;
constexpr uint32_t STM32F7_I2C_CR1_ANFOFF = 1u << 12u;
constexpr uint32_t STM32F7_I2C_CR1_TXDMAEN = 1u << 14u;
constexpr uint32_t STM32F7_I2C_CR1_RXDMAEN = 1u << 15u;
constexpr uint32_t STM32F7_I2C_CR1_SBC = 1u << 16u;
constexpr uint32_t STM32F7_I2C_CR1_NOSTRETCH = 1u << 17u;
constexpr uint32_t STM32F7_I2C_CR1_GCEN = 1u << 19u;
constexpr uint32_t STM32F7_I2C_CR1_SMBHEN = 1u << 20u;
constexpr uint32_t STM32F7_I2C_CR1_SMBDEN = 1u << 21u;
constexpr uint32_t STM32F7_I2C_CR1_ALERTEN = 1u << 22u;
constexpr uint32_t STM32F7_I2C_CR1_PECEN = 1u << 23u;

constexpr uint32_t STM32F7_I2C_CR2_SADD_SHIFT = 0u;
constexpr uint32_t STM32F7_I2C_CR2_SADD_MASK = 0x3FFu << STM32F7_I2C_CR2_SADD_SHIFT;
constexpr uint32_t STM32F7_I2C_CR2_RD_WRN = 1u << 10u;
constexpr uint32_t STM32F7_I2C_CR2_ADD10 = 1u << 11u;
constexpr uint32_t STM32F7_I2C_CR2_HEAD10R = 1u << 12u;
constexpr uint32_t STM32F7_I2C_CR2_START = 1u << 13u;
constexpr uint32_t STM32F7_I2C_CR2_STOP = 1u << 14u;
constexpr uint32_t STM32F7_I2C_CR2_NACK = 1u << 15u;
constexpr uint32_t STM32F7_I2C_CR2_NBYTES_SHIFT = 16u;
constexpr uint32_t STM32F7_I2C_CR2_NBYTES_MASK = 0xFFu << STM32F7_I2C_CR2_NBYTES_SHIFT;
constexpr uint32_t STM32F7_I2C_CR2_RELOAD = 1u << 24u;
constexpr uint32_t STM32F7_I2C_CR2_AUTOEND = 1u << 25u;
constexpr uint32_t STM32F7_I2C_CR2_PECBYTE = 1u << 26u;

constexpr uint32_t STM32F7_I2C_OAR1_OA1_SHIFT = 0u;
constexpr uint32_t STM32F7_I2C_OAR1_OA1_MASK = 0x3FFu << STM32F7_I2C_OAR1_OA1_SHIFT;
constexpr uint32_t STM32F7_I2C_OAR1_OA1MODE = 1u << 10u;
constexpr uint32_t STM32F7_I2C_OAR1_OA1EN = 1u << 15u;

constexpr uint32_t STM32F7_I2C_OAR2_OA2_SHIFT = 1u;
constexpr uint32_t STM32F7_I2C_OAR2_OA2_MASK = 0x7Fu << STM32F7_I2C_OAR2_OA2_SHIFT;
constexpr uint32_t STM32F7_I2C_OAR2_OA2MSK_SHIFT = 8u;
constexpr uint32_t STM32F7_I2C_OAR2_OA2MSK_MASK = 0x7u << STM32F7_I2C_OAR2_OA2MSK_SHIFT;
constexpr uint32_t STM32F7_I2C_OAR2_OA2EN = 1u << 15u;

constexpr uint32_t STM32F7_I2C_TIMINGR_SCLL_SHIFT = 0u;
constexpr uint32_t STM32F7_I2C_TIMINGR_SCLL_MASK = 0xFFu << STM32F7_I2C_TIMINGR_SCLL_SHIFT;
constexpr uint32_t STM32F7_I2C_TIMINGR_SCLH_SHIFT = 8u;
constexpr uint32_t STM32F7_I2C_TIMINGR_SCLH_MASK = 0xFFu << STM32F7_I2C_TIMINGR_SCLH_SHIFT;
constexpr uint32_t STM32F7_I2C_TIMINGR_SDADEL_SHIFT = 16u;
constexpr uint32_t STM32F7_I2C_TIMINGR_SDADEL_MASK = 0xFu << STM32F7_I2C_TIMINGR_SDADEL_SHIFT;
constexpr uint32_t STM32F7_I2C_TIMINGR_SCLDEL_SHIFT = 20u;
constexpr uint32_t STM32F7_I2C_TIMINGR_SCLDEL_MASK = 0xFu << STM32F7_I2C_TIMINGR_SCLDEL_SHIFT;
constexpr uint32_t STM32F7_I2C_TIMINGR_PRESC_SHIFT = 28u;
constexpr uint32_t STM32F7_I2C_TIMINGR_PRESC_MASK = 0xFu << STM32F7_I2C_TIMINGR_PRESC_SHIFT;

constexpr uint32_t STM32F7_I2C_TIMEOUTR_TIMEOUTA_SHIFT = 0u;
constexpr uint32_t STM32F7_I2C_TIMEOUTR_TIMEOUTA_MASK = 0xFFFu << STM32F7_I2C_TIMEOUTR_TIMEOUTA_SHIFT;
constexpr uint32_t STM32F7_I2C_TIMEOUTR_TIDLE = 1u << 12u;
constexpr uint32_t STM32F7_I2C_TIMEOUTR_TIMOUTEN = 1u << 15u;
constexpr uint32_t STM32F7_I2C_TIMEOUTR_TIMEOUTB_SHIFT = 16u;
constexpr uint32_t STM32F7_I2C_TIMEOUTR_TIMEOUTB_MASK = 0xFFFu << STM32F7_I2C_TIMEOUTR_TIMEOUTB_SHIFT;
constexpr uint32_t STM32F7_I2C_TIMEOUTR_TEXTEN = 1u << 31u;

constexpr uint32_t STM32F7_I2C_ISR_TXE = 1u << 0u;
constexpr uint32_t STM32F7_I2C_ISR_TXIS = 1u << 1u;
constexpr uint32_t STM32F7_I2C_ISR_RXNE = 1u << 2u;
constexpr uint32_t STM32F7_I2C_ISR_ADDR = 1u << 3u;
constexpr uint32_t STM32F7_I2C_ISR_NACKF = 1u << 4u;
constexpr uint32_t STM32F7_I2C_ISR_STOPF = 1u << 5u;
constexpr uint32_t STM32F7_I2C_ISR_TC = 1u << 6u;
constexpr uint32_t STM32F7_I2C_ISR_TCR = 1u << 7u;
constexpr uint32_t STM32F7_I2C_ISR_BERR = 1u << 8u;
constexpr uint32_t STM32F7_I2C_ISR_ARLO = 1u << 9u;
constexpr uint32_t STM32F7_I2C_ISR_OVR = 1u << 10u;
constexpr uint32_t STM32F7_I2C_ISR_PECERR = 1u << 11u;
constexpr uint32_t STM32F7_I2C_ISR_TIMEOUT = 1u << 12u;
constexpr uint32_t STM32F7_I2C_ISR_ALERT = 1u << 13u;
constexpr uint32_t STM32F7_I2C_ISR_BUSY = 1u << 15u;
constexpr uint32_t STM32F7_I2C_ISR_DIR = 1u << 16u;
constexpr uint32_t STM32F7_I2C_ISR_ADDCODE_SHIFT = 17u;
constexpr uint32_t STM32F7_I2C_ISR_ADDCODE_MASK = 0x7Fu << STM32F7_I2C_ISR_ADDCODE_SHIFT;

constexpr uint32_t STM32F7_I2C_ICR_ADDRCF = 1u << 3u;
constexpr uint32_t STM32F7_I2C_ICR_NACKCF = 1u << 4u;
constexpr uint32_t STM32F7_I2C_ICR_STOPCF = 1u << 5u;
constexpr uint32_t STM32F7_I2C_ICR_BERRCF = 1u << 8u;
constexpr uint32_t STM32F7_I2C_ICR_ARLOCF = 1u << 9u;
constexpr uint32_t STM32F7_I2C_ICR_OVRCF = 1u << 10u;
constexpr uint32_t STM32F7_I2C_ICR_PECCF = 1u << 11u;
constexpr uint32_t STM32F7_I2C_ICR_TIMOUTCF = 1u << 12u;
constexpr uint32_t STM32F7_I2C_ICR_ALERTCF = 1u << 13u;

constexpr uint32_t STM32F7_I2C_PECR_PEC_SHIFT = 0u;
constexpr uint32_t STM32F7_I2C_PECR_PEC_MASK = 0xFFu << STM32F7_I2C_PECR_PEC_SHIFT;

constexpr uint32_t STM32F7_I2C_RXDR_RXDATA_SHIFT = 0u;
constexpr uint32_t STM32F7_I2C_RXDR_RXDATA_MASK = 0xFFu << STM32F7_I2C_RXDR_RXDATA_SHIFT;

constexpr uint32_t STM32F7_I2C_TXDR_TXDATA_SHIFT = 0u;
constexpr uint32_t STM32F7_I2C_TXDR_TXDATA_MASK = 0xFFu << STM32F7_I2C_TXDR_TXDATA_SHIFT;
