cmake_minimum_required(VERSION 3.31)

project(simple_rtos LANGUAGES C ASM)

# Defaults for this project; reusable targets publish their language requirements.
set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

include(cmake/firmware_options.cmake)
include(cmake/firmware.cmake)

add_subdirectory(apps)
