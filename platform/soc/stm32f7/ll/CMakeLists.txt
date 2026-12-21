function(add_soc_ll name)
    set(target "soc_${name}_ll")
    add_library(${target} STATIC ${ARGN})
    add_library(soc::${name}_ll ALIAS ${target})

    target_link_libraries(${target}
        PUBLIC
            soc::headers
        PRIVATE
            firmware::options
            platform::cpu_options
            platform::assert
    )
endfunction()

add_soc_ll(clock clock.c)
target_include_directories(soc_clock_ll PRIVATE
    "${SOC_DEVICE_DIR}/private"
)

add_soc_ll(gpio gpio.c)
target_link_libraries(soc_gpio_ll PRIVATE soc::clock_ll)

add_soc_ll(dma dma.c)
target_link_libraries(soc_dma_ll PRIVATE soc::clock_ll)

add_soc_ll(usart usart.c)
add_soc_ll(i2c i2c.c i2c_timing.c)
