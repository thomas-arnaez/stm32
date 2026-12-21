# Use the default device layout so this image boots directly from flash.
firmware_add_executable(uart
    SOURCES
        main.c
    LIBRARIES
        platform::board_headers
        soc::clock_ll
        soc::gpio_ll
        soc::usart_ll
        platform::assert
)
