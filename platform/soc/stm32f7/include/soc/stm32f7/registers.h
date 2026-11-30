#pragma once

#if defined(STM32F756xx)
#include <soc/stm32f7/device.h>
#else
#error "No supported STM32F7 device selected"
#endif

#include <soc/stm32f7/registers/dma.h>
#include <soc/stm32f7/registers/gpio.h>
#include <soc/stm32f7/registers/i2c.h>
#include <soc/stm32f7/registers/rcc.h>
#include <soc/stm32f7/registers/syscfg.h>
#include <soc/stm32f7/registers/usart.h>
