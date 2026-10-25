include("${PROJECT_SOURCE_DIR}/cmake/platform.cmake")
add_subdirectory("${PROJECT_SOURCE_DIR}/platform" "${PROJECT_BINARY_DIR}/platform" EXCLUDE_FROM_ALL)
add_subdirectory("${PROJECT_SOURCE_DIR}/bootloader" "${PROJECT_BINARY_DIR}/bootloader" EXCLUDE_FROM_ALL)

include("${PROJECT_SOURCE_DIR}/products/nucleo_demo/partitions.cmake")

firmware_add_executable(bootloader
    ROM_ORIGIN "${BOOT_ROM_ORIGIN}"
    ROM_LENGTH "${BOOT_ROM_LENGTH}"
    SOURCES
        main.c
    LIBRARIES
        bootloader::core
)

configure_file(layout.h.in "${CMAKE_CURRENT_BINARY_DIR}/include/layout.h" @ONLY)
target_include_directories(bootloader PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/include")
