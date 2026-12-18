add_library(soc_clock_ll STATIC
    clock.c
)
add_library(soc::clock_ll ALIAS soc_clock_ll)

target_link_libraries(soc_clock_ll
    PUBLIC
        soc::headers
    PRIVATE
        firmware::options
        platform::cpu_options
        platform::assert
)

add_library(soc_gpio_ll STATIC
    gpio.c
)
add_library(soc::gpio_ll ALIAS soc_gpio_ll)

target_link_libraries(soc_gpio_ll
    PUBLIC
        soc::headers
    PRIVATE
        firmware::options
        platform::cpu_options
        platform::assert
        soc::clock_ll
)

add_library(soc_dma_ll STATIC
    dma.c
)
add_library(soc::dma_ll ALIAS soc_dma_ll)

target_link_libraries(soc_dma_ll
    PUBLIC
        soc::headers
    PRIVATE
        firmware::options
        platform::cpu_options
        platform::assert
        soc::clock_ll
)

add_library(soc_usart_ll STATIC
    usart.c
)
add_library(soc::usart_ll ALIAS soc_usart_ll)

target_link_libraries(soc_usart_ll
    PUBLIC
        soc::headers
    PRIVATE
        firmware::options
        platform::cpu_options
        platform::assert
)

add_library(soc_i2c_ll STATIC
    i2c.c
	i2c_timing.c
)
add_library(soc::i2c_ll ALIAS soc_i2c_ll)

target_link_libraries(soc_i2c_ll
    PUBLIC
        soc::headers
    PRIVATE
        firmware::options
        platform::cpu_options
        platform::assert
)
