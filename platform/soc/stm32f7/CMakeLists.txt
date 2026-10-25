add_subdirectory("devices/${SOC_DEVICE}")

add_library(soc_headers INTERFACE)
add_library(soc::headers ALIAS soc_headers)

target_include_directories(soc_headers INTERFACE
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
)

# Hardware interfaces depend only on the selected device definitions.
target_link_libraries(soc_headers INTERFACE
    soc::device_headers
)

add_subdirectory(ll)
