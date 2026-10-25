add_library(rtos_board STATIC
    board.c
)
add_library(rtos::board ALIAS rtos_board)

target_include_directories(rtos_board PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
)

target_link_libraries(rtos_board
    PUBLIC
        rtos::gpio
    PRIVATE
        firmware::options
        platform::cpu_options
        rtos::gpio_internal
        platform::board_headers
)
