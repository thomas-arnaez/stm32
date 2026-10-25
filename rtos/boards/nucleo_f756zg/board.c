#include <rtos/board.h>
#include <platform/board.h>
#include <rtos/drivers/gpio.h>
#include <rtos/internal/drivers/gpio/stm32f7.h>

static_assert(BOARD_LD1.port < STM32F7_GPIO_PORT_COUNT &&
			  (STM32F7_GPIO_BACKEND_PORT_MASK & (1u << BOARD_LD1.port)) != 0u,
			  "LD1 requires an implemented GPIO backend port");
static_assert(BOARD_LD2.port < STM32F7_GPIO_PORT_COUNT &&
			  (STM32F7_GPIO_BACKEND_PORT_MASK & (1u << BOARD_LD2.port)) != 0u,
			  "LD2 requires an implemented GPIO backend port");
static_assert(BOARD_LD3.port < STM32F7_GPIO_PORT_COUNT &&
			  (STM32F7_GPIO_BACKEND_PORT_MASK & (1u << BOARD_LD3.port)) != 0u,
			  "LD3 requires an implemented GPIO backend port");

static_assert(BOARD_LD1.number < STM32F7_GPIO_PIN_COUNT, "Invalid LD1 pin");
static_assert(BOARD_LD2.number < STM32F7_GPIO_PIN_COUNT, "Invalid LD2 pin");
static_assert(BOARD_LD3.number < STM32F7_GPIO_PIN_COUNT, "Invalid LD3 pin");

/* These descriptors contain object addresses, so they use const rather than
 * C23 constexpr, which restricts pointer values to null pointer constants.
 */
const gpio_pin_t board_ld1 = {
	.port = &stm32f7_gpio_ports[BOARD_LD1.port],
	.number = BOARD_LD1.number,
	.polarity = BOARD_LD1_ACTIVE_LOW ? GPIO_ACTIVE_LOW : GPIO_ACTIVE_HIGH,
};

const gpio_pin_t board_ld2 = {
	.port = &stm32f7_gpio_ports[BOARD_LD2.port],
	.number = BOARD_LD2.number,
	.polarity = BOARD_LD2_ACTIVE_LOW ? GPIO_ACTIVE_LOW : GPIO_ACTIVE_HIGH,
};

const gpio_pin_t board_ld3 = {
	.port = &stm32f7_gpio_ports[BOARD_LD3.port],
	.number = BOARD_LD3.number,
	.polarity = BOARD_LD3_ACTIVE_LOW ? GPIO_ACTIVE_LOW : GPIO_ACTIVE_HIGH,
};
