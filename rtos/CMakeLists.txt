if(NOT TARGET platform::board_headers)
    message(FATAL_ERROR "Add the selected platform before adding rtos/")
endif()

add_library(rtos_headers INTERFACE)
add_library(rtos::headers ALIAS rtos_headers)

target_include_directories(rtos_headers INTERFACE
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
)

target_link_libraries(rtos_headers INTERFACE
    firmware::language
)

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/boards/${BOARD}/CMakeLists.txt")
    message(FATAL_ERROR
        "Board '${BOARD}' has no RTOS binding. "
        "Expected ${CMAKE_CURRENT_SOURCE_DIR}/boards/${BOARD}/CMakeLists.txt"
    )
endif()

add_subdirectory(drivers)
add_subdirectory("boards/${BOARD}")
