include("${PROJECT_SOURCE_DIR}/cmake/platform.cmake")
add_subdirectory("${PROJECT_SOURCE_DIR}/platform" "${PROJECT_BINARY_DIR}/platform" EXCLUDE_FROM_ALL)

firmware_add_executable(i2c
    SOURCES
        main.c
    LIBRARIES
        platform::board_headers
        soc::clock_ll
        soc::gpio_ll
        soc::i2c_ll
        platform::assert
)
