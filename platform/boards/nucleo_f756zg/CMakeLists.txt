add_library(platform_board_headers INTERFACE)
add_library(platform::board_headers ALIAS platform_board_headers)

target_include_directories(platform_board_headers INTERFACE
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
)

target_link_libraries(platform_board_headers INTERFACE
    soc::headers
)
