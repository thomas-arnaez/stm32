#include <rtos/board.h>
#include <platform/board.h>
#include <rtos/internal/drivers/gpio/stm32f7.h>

static_assert(BOARD_LD1.port < STM32F7_GPIO_PORT_COUNT && BOARD_LD1.number < STM32F7_GPIO_PIN_COUNT, "Invalid LD1 pin");
static_assert(BOARD_LD2.port < STM32F7_GPIO_PORT_COUNT && BOARD_LD2.number < STM32F7_GPIO_PIN_COUNT, "Invalid LD2 pin");
static_assert(BOARD_LD3.port < STM32F7_GPIO_PORT_COUNT && BOARD_LD3.number < STM32F7_GPIO_PIN_COUNT, "Invalid LD3 pin");

const gpio_pin_t board_ld1 = {
	.pin = BOARD_LD1,
	.polarity = BOARD_LD1_ACTIVE_LOW ? GPIO_ACTIVE_LOW : GPIO_ACTIVE_HIGH,
};

const gpio_pin_t board_ld2 = {
	.pin = BOARD_LD2,
	.polarity = BOARD_LD2_ACTIVE_LOW ? GPIO_ACTIVE_LOW : GPIO_ACTIVE_HIGH,
};

const gpio_pin_t board_ld3 = {
	.pin = BOARD_LD3,
	.polarity = BOARD_LD3_ACTIVE_LOW ? GPIO_ACTIVE_LOW : GPIO_ACTIVE_HIGH,
};
