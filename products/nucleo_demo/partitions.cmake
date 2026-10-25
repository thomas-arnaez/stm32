if(NOT BOARD STREQUAL "nucleo_f756zg")
    message(FATAL_ERROR "The nucleo_demo layout requires BOARD=nucleo_f756zg")
endif()

# Reserve the first STM32F756ZG flash erase sector for the bootloader.
set(BOOT_ROM_ORIGIN "${SOC_FLASH_ORIGIN}")
set(BOOT_ROM_LENGTH 0x00008000)

# Applications are alternative payloads for this one slot.
math(EXPR APP_ROM_ORIGIN "${BOOT_ROM_ORIGIN} + ${BOOT_ROM_LENGTH}"
    OUTPUT_FORMAT HEXADECIMAL
)
math(EXPR APP_ROM_LENGTH "${SOC_FLASH_LENGTH} - ${BOOT_ROM_LENGTH}"
    OUTPUT_FORMAT HEXADECIMAL
)

set(APP_RAM_ORIGIN "${PLATFORM_RAM_ORIGIN}")
set(APP_RAM_LENGTH "${PLATFORM_RAM_LENGTH}")

# Every image configuration validates the same application entry contract.
firmware_validate_layout("application slot"
    ROM_ORIGIN "${APP_ROM_ORIGIN}"
    ROM_LENGTH "${APP_ROM_LENGTH}"
    RAM_ORIGIN "${APP_RAM_ORIGIN}"
    RAM_LENGTH "${APP_RAM_LENGTH}"
)
firmware_validate_flash_partition(bootloader "${BOOT_ROM_ORIGIN}" "${BOOT_ROM_LENGTH}")
firmware_validate_flash_partition(application "${APP_ROM_ORIGIN}" "${APP_ROM_LENGTH}")

if(NOT BOOT_ROM_ORIGIN EQUAL SOC_FLASH_ORIGIN)
    message(FATAL_ERROR "The bootloader must start at the device flash origin")
endif()

math(EXPR boot_rom_end "${BOOT_ROM_ORIGIN} + ${BOOT_ROM_LENGTH}")
math(EXPR app_rom_end "${APP_ROM_ORIGIN} + ${APP_ROM_LENGTH}")
if(BOOT_ROM_ORIGIN LESS app_rom_end AND APP_ROM_ORIGIN LESS boot_rom_end)
    message(FATAL_ERROR "The bootloader and application flash partitions must not overlap")
endif()
