#include <platform/assert.h>
#include <platform/board.h>

#include <soc/stm32f7/device.h>
#include <soc/stm32f7/ll/clock.h>
#include <soc/stm32f7/ll/gpio.h>
#include <soc/stm32f7/ll/usart.h>

void main(void) {
	constexpr stm32f7_clock_source_t uart_source = STM32F7_CLOCK_SOURCE_PCLK1;
	constexpr uint32_t baud = 115200u;

	uint32_t usart_clock_hz;
	const bool source_selected = stm32f7_clock_ll_select_usart3(uart_source, &usart_clock_hz);
	ASSERT(source_selected);

	const bool tx_clock_enabled = stm32f7_gpio_ll_enable_clock(BOARD_UART_TX.port);
	ASSERT(tx_clock_enabled);

	if (BOARD_UART_RX.port != BOARD_UART_TX.port) {
		const bool rx_clock_enabled = stm32f7_gpio_ll_enable_clock(BOARD_UART_RX.port);
		ASSERT(rx_clock_enabled);
	}

	const bool usart_clock_enabled = stm32f7_clock_ll_enable(
		STM32F7_CLOCK_BUS_APB1,
		STM32F7_RCC_APB1ENR_USART3EN);
	ASSERT(usart_clock_enabled);

	constexpr stm32f7_gpio_config_t tx_config = {
		.mode = STM32F7_GPIO_MODE_AF,
		.output_type = STM32F7_GPIO_OUTPUT_TYPE_PUSH_PULL,
		.speed = STM32F7_GPIO_OUTPUT_SPEED_MEDIUM,
		.pull = STM32F7_GPIO_PULL_NONE,
		.alternate = BOARD_UART_TX_AF
	};

	constexpr stm32f7_gpio_config_t rx_config = {
		.mode = STM32F7_GPIO_MODE_AF,
		.output_type = STM32F7_GPIO_OUTPUT_TYPE_PUSH_PULL,
		.speed = STM32F7_GPIO_OUTPUT_SPEED_MEDIUM,
		.pull = STM32F7_GPIO_PULL_UP,
		.alternate = BOARD_UART_RX_AF
	};

	stm32f7_gpio_ll_configure(BOARD_UART_TX, &tx_config);
	stm32f7_gpio_ll_configure(BOARD_UART_RX, &rx_config);

	stm32f7_usart_registers_t* const usart =
		(stm32f7_usart_registers_t*)STM32F7_USART3_BASE;

	stm32f7_usart_ll_set_format(usart, STM32F7_USART_WORD_8, STM32F7_USART_PARITY_NONE, STM32F7_USART_STOP_BITS_1);
	stm32f7_usart_ll_set_baud(usart, usart_clock_hz, baud, STM32F7_USART_OVERSAMPLING_16);
	stm32f7_usart_ll_enable(usart, STM32F7_USART_DIRECTION_TX_RX);

	uint16_t received = 0u;
	bool echo_pending = false;

	for (;;) {
		if (!echo_pending &&
			stm32f7_usart_ll_try_read(usart, &received)) {
			echo_pending = true;
		}

		if (echo_pending &&
			stm32f7_usart_ll_try_write(usart, (uint8_t)(received + 1u))) {
			echo_pending = false;
		}
	}
}
