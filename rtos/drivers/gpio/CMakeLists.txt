add_library(rtos_gpio_internal INTERFACE)
add_library(rtos::gpio_internal ALIAS rtos_gpio_internal)

target_include_directories(rtos_gpio_internal INTERFACE
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
)

target_link_libraries(rtos_gpio_internal INTERFACE
    rtos::headers
    soc::headers
)

add_library(rtos_gpio STATIC
    "${SOC}.c"
)
add_library(rtos::gpio ALIAS rtos_gpio)

target_link_libraries(rtos_gpio
    PUBLIC
        rtos::headers
    PRIVATE
        firmware::options
        platform::cpu_options
        platform::assert
        rtos::gpio_internal
        soc::headers
        soc::clock_ll
)
