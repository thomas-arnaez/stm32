include_guard(GLOBAL)

# Preserve explicitly empty single-value arguments so they cannot select defaults.
cmake_policy(SET CMP0174 NEW)

include("${CMAKE_CURRENT_LIST_DIR}/linker.cmake")

function(firmware_add_executable target)
    cmake_parse_arguments(PARSE_ARGV 1 firmware
        ""
        "ROM_ORIGIN;ROM_LENGTH;RAM_ORIGIN;RAM_LENGTH;STACK_SIZE"
        "SOURCES;LIBRARIES"
    )

    if(firmware_UNPARSED_ARGUMENTS)
        message(FATAL_ERROR
            "Unknown arguments for firmware '${target}': "
            "${firmware_UNPARSED_ARGUMENTS}"
        )
    endif()

    if(firmware_KEYWORDS_MISSING_VALUES)
        message(FATAL_ERROR
            "Missing values for firmware '${target}': "
            "${firmware_KEYWORDS_MISSING_VALUES}"
        )
    endif()

    foreach(option ROM_ORIGIN ROM_LENGTH RAM_ORIGIN RAM_LENGTH STACK_SIZE)
        if(DEFINED firmware_${option} AND "${firmware_${option}}" STREQUAL "")
            message(FATAL_ERROR "Firmware '${target}' ${option} must not be empty")
        endif()
    endforeach()

    if(NOT firmware_SOURCES)
        message(FATAL_ERROR
            "Firmware '${target}' requires at least one source"
        )
    endif()

    add_executable(${target}
        ${firmware_SOURCES}
    )

    set_target_properties(${target} PROPERTIES
        SUFFIX ".elf"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
    )

    target_link_libraries(${target} PRIVATE
        platform::cpu_options
        # Include reset and vector objects directly in each image.
        platform::startup
        ${firmware_LIBRARIES}
        firmware::options
        gcc
    )

    set(linker_arguments)
    foreach(option ROM_ORIGIN ROM_LENGTH RAM_ORIGIN RAM_LENGTH STACK_SIZE)
        if(DEFINED firmware_${option})
            list(APPEND linker_arguments ${option} "${firmware_${option}}")
        endif()
    endforeach()
    firmware_configure_linker(${target} ${linker_arguments})

    set(map_file "${CMAKE_BINARY_DIR}/${target}.map")

    target_link_options(${target} PRIVATE
        -nostdlib
        # Bare-metal flash uses section alignment rather than OS page alignment.
        "LINKER:--nmagic"
        "LINKER:--gc-sections"
        "LINKER:-Map,${map_file}"
    )
    set_property(TARGET ${target} APPEND PROPERTY
        ADDITIONAL_CLEAN_FILES "${map_file}"
    )

    add_custom_command(TARGET ${target} POST_BUILD
        COMMAND "${CMAKE_SIZE}"
            "$<TARGET_FILE:${target}>"
        VERBATIM
    )
endfunction()
