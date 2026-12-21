#include <platform/assert.h>
#include <platform/board.h>

#include <soc/stm32f7/ll/clock.h>
#include <soc/stm32f7/ll/gpio.h>
#include <soc/stm32f7/ll/i2c.h>
#include <soc/stm32f7/ll/i2c_timing.h>

static void configure_line(stm32f7_gpio_pin_t pin, uint8_t alternate) {
	const stm32f7_gpio_config_t config = {
		.mode = STM32F7_GPIO_MODE_AF,
		.output_type = STM32F7_GPIO_OUTPUT_TYPE_OPEN_DRAIN,
		.speed = STM32F7_GPIO_OUTPUT_SPEED_MEDIUM,
		.pull = STM32F7_GPIO_PULL_NONE,
		.alternate = alternate,
	};
	stm32f7_gpio_ll_configure(pin, &config);
}

void main(void) {
	constexpr stm32f7_clock_source_t i2c_source = STM32F7_CLOCK_SOURCE_HSI;
	stm32f7_i2c_registers_t* const i2c = BOARD_I2C;
	stm32f7_i2c_timing_request_t request = {
		.mode = STM32F7_I2C_MODE_STANDARD,
		.scl_max_hz = 100'000u,
		.rise_max_ns = 1000u,
		.fall_max_ns = 300u,
		.analog_filter_enabled = true,
		.digital_filter = 0u,
	};

	const bool source_selected = stm32f7_clock_ll_select_i2c(i2c, i2c_source, &request.kernel_hz);
	ASSERT(source_selected);

	stm32f7_i2c_config_t config;
	const bool timing_found = stm32f7_i2c_calculate_timing(&request, &config);
	ASSERT(timing_found);

	const bool scl_clock_enabled = stm32f7_gpio_ll_enable_clock(BOARD_I2C_SCL.port);
	ASSERT(scl_clock_enabled);
	if (BOARD_I2C_SDA.port != BOARD_I2C_SCL.port) {
		const bool sda_clock_enabled = stm32f7_gpio_ll_enable_clock(BOARD_I2C_SDA.port);
		ASSERT(sda_clock_enabled);
	}

	const bool i2c_clock_enabled = stm32f7_clock_ll_enable_i2c(i2c);
	ASSERT(i2c_clock_enabled);
	stm32f7_i2c_ll_configure(i2c, &config);
	configure_line(BOARD_I2C_SCL, BOARD_I2C_SCL_AF);
	configure_line(BOARD_I2C_SDA, BOARD_I2C_SDA_AF);

	/* With the controller disabled, external pull-ups should hold both lines high. */
	ASSERT(stm32f7_gpio_ll_read(BOARD_I2C_SCL));
	ASSERT(stm32f7_gpio_ll_read(BOARD_I2C_SDA));
	stm32f7_i2c_ll_enable(i2c);

	/* LD1 indicates idle-high startup. No transfer is issued. */
	const bool led_clock_enabled = stm32f7_gpio_ll_enable_clock(BOARD_LD1.port);
	ASSERT(led_clock_enabled);
	constexpr stm32f7_gpio_config_t led = {.mode = STM32F7_GPIO_MODE_GP_OUTPUT};
	stm32f7_gpio_ll_write(BOARD_LD1, !BOARD_LD1_ACTIVE_LOW);
	stm32f7_gpio_ll_configure(BOARD_LD1, &led);
}
