include_guard(GLOBAL)

# Public headers use C23 features independently of firmware warning policy.
add_library(firmware_language INTERFACE)
add_library(firmware::language ALIAS firmware_language)

target_compile_features(firmware_language INTERFACE c_std_23)

add_library(firmware_options INTERFACE)
add_library(firmware::options ALIAS firmware_options)

target_link_libraries(firmware_options INTERFACE
    firmware::language
)

target_compile_options(firmware_options INTERFACE
    $<$<COMPILE_LANGUAGE:C>:-ffreestanding>
    $<$<COMPILE_LANGUAGE:C>:-fno-builtin>
    $<$<COMPILE_LANGUAGE:C>:-ffunction-sections>
    $<$<COMPILE_LANGUAGE:C>:-fdata-sections>
    $<$<COMPILE_LANGUAGE:C>:-fno-unwind-tables>
    $<$<COMPILE_LANGUAGE:C>:-fno-asynchronous-unwind-tables>
    $<$<COMPILE_LANGUAGE:C>:-Wall>
    $<$<COMPILE_LANGUAGE:C>:-Wextra>
    $<$<COMPILE_LANGUAGE:C>:-Wpedantic>
)
