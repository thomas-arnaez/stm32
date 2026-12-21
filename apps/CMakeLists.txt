set(APP "bootloader" CACHE STRING "Application directory under apps/")

if(NOT APP MATCHES "^[A-Za-z0-9_][A-Za-z0-9_-]*$"
   OR NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${APP}/CMakeLists.txt")
    message(FATAL_ERROR "Unknown APP '${APP}'; expected apps/<APP>/CMakeLists.txt")
endif()

message(STATUS "App   : ${APP}")

include("${PROJECT_SOURCE_DIR}/cmake/platform.cmake")
add_subdirectory("${PROJECT_SOURCE_DIR}/platform" "${PROJECT_BINARY_DIR}/platform" EXCLUDE_FROM_ALL)

add_subdirectory("${APP}")
