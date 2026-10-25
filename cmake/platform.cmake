# Include in the image's top-level scope before adding platform/ and consumers.
# Resolve paths relative to this module so external image projects can reuse it.
cmake_path(SET PLATFORM_ROOT NORMALIZE "${CMAKE_CURRENT_LIST_DIR}/../platform")

set(BOARD "nucleo_f756zg"
    CACHE STRING
    "Board to build"
)
set_property(CACHE BOARD PROPERTY STRINGS
    nucleo_f756zg
)

set(PLATFORM_BOARD_DIR "${PLATFORM_ROOT}/boards/${BOARD}")

if(NOT EXISTS "${PLATFORM_BOARD_DIR}/board.cmake")
    message(FATAL_ERROR
        "Unknown board '${BOARD}'. "
        "Expected ${PLATFORM_BOARD_DIR}/board.cmake"
    )
endif()

include("${PLATFORM_BOARD_DIR}/board.cmake")

foreach(required_variable SOC SOC_DEVICE BOARD_DEFAULT_RAM_REGION)
    if(NOT DEFINED ${required_variable}
       OR "${${required_variable}}" STREQUAL "")
        message(FATAL_ERROR
            "Board '${BOARD}' did not set ${required_variable}"
        )
    endif()
endforeach()

set(SOC_DIR "${PLATFORM_ROOT}/soc/${SOC}")
set(SOC_DEVICE_DIR "${SOC_DIR}/devices/${SOC_DEVICE}")

if(NOT EXISTS "${SOC_DIR}/CMakeLists.txt")
    message(FATAL_ERROR
        "Unsupported SoC '${SOC}'. Expected ${SOC_DIR}/CMakeLists.txt"
    )
endif()

if(NOT EXISTS "${SOC_DEVICE_DIR}/device.cmake")
    message(FATAL_ERROR
        "Unsupported device '${SOC_DEVICE}' for SoC '${SOC}'. "
        "Expected ${SOC_DEVICE_DIR}/device.cmake"
    )
endif()

if(NOT EXISTS "${SOC_DEVICE_DIR}/CMakeLists.txt")
    message(FATAL_ERROR
        "Device '${SOC_DEVICE}' does not define a build target. "
        "Expected ${SOC_DEVICE_DIR}/CMakeLists.txt"
    )
endif()

if(NOT EXISTS "${SOC_DEVICE_DIR}/memory.cmake")
    message(FATAL_ERROR
        "Device '${SOC_DEVICE}' has no physical memory description. "
        "Expected ${SOC_DEVICE_DIR}/memory.cmake"
    )
endif()

include("${SOC_DEVICE_DIR}/device.cmake")
include("${SOC_DEVICE_DIR}/memory.cmake")

if(NOT BOARD_DEFAULT_RAM_REGION IN_LIST SOC_RAM_REGIONS)
    message(FATAL_ERROR
        "Board '${BOARD}' selected unknown RAM region '${BOARD_DEFAULT_RAM_REGION}'"
    )
endif()

set(PLATFORM_RAM_ORIGIN "${SOC_${BOARD_DEFAULT_RAM_REGION}_ORIGIN}")
set(PLATFORM_RAM_LENGTH "${SOC_${BOARD_DEFAULT_RAM_REGION}_LENGTH}")

foreach(required_variable ARCH ARCH_CPU SOC_DEVICE_DEFINE SOC_IRQ_COUNT SOC_VECTOR_ALIGNMENT)
    if(NOT DEFINED ${required_variable}
       OR "${${required_variable}}" STREQUAL "")
        message(FATAL_ERROR
            "${required_variable} was not provided by "
            "${SOC_DEVICE_DIR}/device.cmake"
        )
    endif()
endforeach()

set(ARCH_DIR "${PLATFORM_ROOT}/arch/${ARCH}")

if(NOT EXISTS "${ARCH_DIR}/CMakeLists.txt")
    message(FATAL_ERROR
        "Unsupported architecture '${ARCH}'. "
        "Expected ${ARCH_DIR}/CMakeLists.txt"
    )
endif()

if(NOT EXISTS "${PLATFORM_BOARD_DIR}/CMakeLists.txt")
    message(FATAL_ERROR
        "Board '${BOARD}' does not define hardware targets. "
        "Expected ${PLATFORM_BOARD_DIR}/CMakeLists.txt"
    )
endif()

message(STATUS "Board : ${BOARD}")
message(STATUS "SoC   : ${SOC}")
message(STATUS "Device: ${SOC_DEVICE}")
