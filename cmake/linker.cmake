include_guard(GLOBAL)
cmake_policy(SET CMP0174 NEW)

include("${CMAKE_CURRENT_LIST_DIR}/layout.cmake")

function(firmware_configure_linker target)
    cmake_parse_arguments(PARSE_ARGV 1 linker
        ""
        "ROM_ORIGIN;ROM_LENGTH;RAM_ORIGIN;RAM_LENGTH;STACK_SIZE"
        ""
    )

    if(linker_UNPARSED_ARGUMENTS OR linker_KEYWORDS_MISSING_VALUES)
        message(FATAL_ERROR
            "Invalid linker arguments for '${target}': "
            "${linker_UNPARSED_ARGUMENTS};${linker_KEYWORDS_MISSING_VALUES}"
        )
    endif()

    foreach(option ROM_ORIGIN ROM_LENGTH RAM_ORIGIN RAM_LENGTH STACK_SIZE)
        if(DEFINED linker_${option} AND "${linker_${option}}" STREQUAL "")
            message(FATAL_ERROR "Firmware '${target}' ${option} must not be empty")
        endif()
    endforeach()

    # Each image starts with full flash and the board's selected RAM bank.
    set(IMAGE_ROM_ORIGIN "${SOC_FLASH_ORIGIN}")
    set(IMAGE_ROM_LENGTH "${SOC_FLASH_LENGTH}")
    set(IMAGE_RAM_ORIGIN "${PLATFORM_RAM_ORIGIN}")
    set(IMAGE_RAM_LENGTH "${PLATFORM_RAM_LENGTH}")

    foreach(region ROM RAM)
        if((DEFINED linker_${region}_ORIGIN AND NOT DEFINED linker_${region}_LENGTH)
           OR (DEFINED linker_${region}_LENGTH AND NOT DEFINED linker_${region}_ORIGIN))
            message(FATAL_ERROR
                "Firmware '${target}' requires ${region}_ORIGIN and ${region}_LENGTH together"
            )
        endif()
        if(DEFINED linker_${region}_ORIGIN)
            set(IMAGE_${region}_ORIGIN "${linker_${region}_ORIGIN}")
            set(IMAGE_${region}_LENGTH "${linker_${region}_LENGTH}")
        endif()
    endforeach()

    if(DEFINED linker_STACK_SIZE)
        set(IMAGE_STACK_SIZE "${linker_STACK_SIZE}")
    else()
        set(IMAGE_STACK_SIZE 0x2000)
    endif()

    firmware_validate_layout("${target}"
        ROM_ORIGIN "${IMAGE_ROM_ORIGIN}"
        ROM_LENGTH "${IMAGE_ROM_LENGTH}"
        RAM_ORIGIN "${IMAGE_RAM_ORIGIN}"
        RAM_LENGTH "${IMAGE_RAM_LENGTH}"
        STACK_SIZE "${IMAGE_STACK_SIZE}"
    )

    set(linker_script "${CMAKE_BINARY_DIR}/generated/${target}/linker.ld")

    # Replace @NAME@ values at configure time. CMake tracks the template as an input.
    configure_file(
        "${ARCH_DIR}/linker.ld.in"
        "${linker_script}"
        @ONLY
    )

    target_link_options(${target} PRIVATE "LINKER:-T,${linker_script}")
    # A changed script must relink the executable even if its object files did not change.
    set_property(TARGET ${target} APPEND PROPERTY LINK_DEPENDS "${linker_script}")

    # Expose the resolved image allocations for inspection.
    set_target_properties(${target} PROPERTIES
        FIRMWARE_ROM_ORIGIN "${IMAGE_ROM_ORIGIN}"
        FIRMWARE_ROM_LENGTH "${IMAGE_ROM_LENGTH}"
        FIRMWARE_RAM_ORIGIN "${IMAGE_RAM_ORIGIN}"
        FIRMWARE_RAM_LENGTH "${IMAGE_RAM_LENGTH}"
    )
endfunction()
