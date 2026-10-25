include("${PROJECT_SOURCE_DIR}/cmake/platform.cmake")
add_subdirectory("${PROJECT_SOURCE_DIR}/platform" "${PROJECT_BINARY_DIR}/platform" EXCLUDE_FROM_ALL)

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
