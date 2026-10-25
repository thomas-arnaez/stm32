include_guard(GLOBAL)
cmake_policy(SET CMP0174 NEW)

function(_firmware_require_u32 name value)
    string(LENGTH "${value}" length)
    if(length GREATER 10 OR NOT "${value}" MATCHES "^(0|[1-9][0-9]*|0[xX][0-9A-Fa-f]+)$")
        message(FATAL_ERROR "${name} must be a 32-bit decimal or hexadecimal literal")
    endif()
    math(EXPR number "${value}")
    if(number GREATER 4294967295)
        message(FATAL_ERROR "${name} must fit in 32 bits")
    endif()
endfunction()

# Validate explicit allocations without creating or linking an executable.
# STACK_SIZE is optional when checking an application slot for a bootloader.
function(firmware_validate_layout name)
    cmake_parse_arguments(PARSE_ARGV 1 layout
        ""
        "ROM_ORIGIN;ROM_LENGTH;RAM_ORIGIN;RAM_LENGTH;STACK_SIZE"
        ""
    )
    if(layout_UNPARSED_ARGUMENTS OR layout_KEYWORDS_MISSING_VALUES)
        message(FATAL_ERROR
            "Invalid layout arguments for '${name}': "
            "${layout_UNPARSED_ARGUMENTS};${layout_KEYWORDS_MISSING_VALUES}"
        )
    endif()

    foreach(option ROM_ORIGIN ROM_LENGTH RAM_ORIGIN RAM_LENGTH)
        if(NOT DEFINED layout_${option})
            message(FATAL_ERROR "Layout '${name}' requires ${option}")
        endif()
        _firmware_require_u32("Layout '${name}' ${option}" "${layout_${option}}")
    endforeach()
    foreach(variable SOC_FLASH_ORIGIN SOC_FLASH_LENGTH SOC_IRQ_COUNT SOC_VECTOR_ALIGNMENT)
        _firmware_require_u32("${variable}" "${${variable}}")
    endforeach()

    foreach(region ROM RAM)
        math(EXPR ${region}_end "${layout_${region}_ORIGIN} + ${layout_${region}_LENGTH}")
        if(layout_${region}_LENGTH EQUAL 0 OR ${region}_end GREATER 4294967295)
            message(FATAL_ERROR
                "Layout '${name}' ${region} must be nonempty with a representable end address"
            )
        endif()
    endforeach()

    math(EXPR flash_end "${SOC_FLASH_ORIGIN} + ${SOC_FLASH_LENGTH}")
    if(layout_ROM_ORIGIN LESS SOC_FLASH_ORIGIN OR ROM_end GREATER flash_end)
        message(FATAL_ERROR "Layout '${name}' ROM allocation lies outside device flash")
    endif()

    set(ram_available FALSE)
    foreach(region IN LISTS SOC_RAM_REGIONS)
        _firmware_require_u32("SOC_${region}_ORIGIN" "${SOC_${region}_ORIGIN}")
        _firmware_require_u32("SOC_${region}_LENGTH" "${SOC_${region}_LENGTH}")
        math(EXPR region_end "${SOC_${region}_ORIGIN} + ${SOC_${region}_LENGTH}")
        if(layout_RAM_ORIGIN GREATER_EQUAL SOC_${region}_ORIGIN AND RAM_end LESS_EQUAL region_end)
            set(ram_available TRUE)
            break()
        endif()
    endforeach()
    if(NOT ram_available)
        message(FATAL_ERROR "Layout '${name}' RAM allocation must fit within one device RAM region")
    endif()

    # The selected Cortex-M startup places the complete vector table at ROM origin.
    math(EXPR alignment_bits "${SOC_VECTOR_ALIGNMENT} & (${SOC_VECTOR_ALIGNMENT} - 1)")
    math(EXPR vector_size "(16 + ${SOC_IRQ_COUNT}) * 4")
    if(SOC_VECTOR_ALIGNMENT LESS 128 OR NOT alignment_bits EQUAL 0
       OR vector_size GREATER SOC_VECTOR_ALIGNMENT)
        message(FATAL_ERROR "Device vector alignment must be a power of two covering the vector table")
    endif()
    math(EXPR vector_offset "${layout_ROM_ORIGIN} % ${SOC_VECTOR_ALIGNMENT}")
    if(NOT vector_offset EQUAL 0)
        message(FATAL_ERROR "Layout '${name}' ROM origin does not meet the device vector alignment")
    endif()
    if(layout_ROM_LENGTH LESS vector_size)
        message(FATAL_ERROR "Layout '${name}' ROM allocation cannot hold the vector table")
    endif()

    # Startup takes its initial MSP from the top of this RAM window.
    math(EXPR stack_alignment "${RAM_end} % 8")
    if(NOT stack_alignment EQUAL 0)
        message(FATAL_ERROR "Layout '${name}' RAM end must be eight-byte aligned")
    endif()
    if(DEFINED layout_STACK_SIZE)
        _firmware_require_u32("Layout '${name}' STACK_SIZE" "${layout_STACK_SIZE}")
        math(EXPR stack_alignment "${layout_STACK_SIZE} % 8")
        if(layout_STACK_SIZE EQUAL 0 OR layout_STACK_SIZE GREATER layout_RAM_LENGTH
           OR NOT stack_alignment EQUAL 0)
            message(FATAL_ERROR
                "Layout '${name}' stack must be nonempty, fit RAM, and be eight-byte aligned"
            )
        endif()
    endif()
endfunction()

# Products use erase-aligned partitions; individual image windows need not occupy
# entire erase sectors. Boundary comparisons are numeric, independent of spelling.
function(firmware_validate_flash_partition name origin length)
    _firmware_require_u32("Partition '${name}' origin" "${origin}")
    _firmware_require_u32("Partition '${name}' length" "${length}")
    if(length EQUAL 0)
        message(FATAL_ERROR "Flash partition '${name}' must be nonempty")
    endif()
    if(NOT SOC_FLASH_ERASE_BOUNDARIES)
        message(FATAL_ERROR "The device must define SOC_FLASH_ERASE_BOUNDARIES for partition validation")
    endif()

    math(EXPR end "${origin} + ${length}")
    foreach(edge "${origin}" "${end}")
        set(on_boundary FALSE)
        foreach(boundary IN LISTS SOC_FLASH_ERASE_BOUNDARIES)
            if(edge EQUAL boundary)
                set(on_boundary TRUE)
                break()
            endif()
        endforeach()
        if(NOT on_boundary)
            message(FATAL_ERROR
                "Flash partition '${name}' must begin and end on device erase boundaries"
            )
        endif()
    endforeach()
endfunction()
