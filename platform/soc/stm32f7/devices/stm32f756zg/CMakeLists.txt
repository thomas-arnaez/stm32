add_library(soc_device_headers INTERFACE)
add_library(soc::device_headers ALIAS soc_device_headers)

target_include_directories(soc_device_headers INTERFACE
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
)

target_link_libraries(soc_device_headers INTERFACE
    firmware::language
)

target_compile_definitions(soc_device_headers INTERFACE
    "${SOC_DEVICE_DEFINE}"
    "SOC_VECTOR_ALIGNMENT=${SOC_VECTOR_ALIGNMENT}"
)
