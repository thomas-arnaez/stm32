if(NOT TARGET platform::cpu_options OR NOT TARGET firmware::options)
    message(FATAL_ERROR
        "Include cmake/firmware_options.cmake and add platform/ before adding bootloader/"
    )
endif()

add_library(bootloader_core STATIC
    boot.c
    handoff.S
)
add_library(bootloader::core ALIAS bootloader_core)

target_include_directories(bootloader_core PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(bootloader_core
    PUBLIC
        firmware::language
    PRIVATE
        platform::cpu_options
        firmware::options
)
