add_library(platform_arch_headers INTERFACE)
add_library(platform::arch_headers ALIAS platform_arch_headers)

target_include_directories(platform_arch_headers INTERFACE
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
)

target_link_libraries(platform_arch_headers INTERFACE
    firmware::language
)

add_library(platform_cpu_options INTERFACE)
add_library(platform::cpu_options ALIAS platform_cpu_options)

target_compile_options(platform_cpu_options INTERFACE
    "-mcpu=${ARCH_CPU}"
    -mthumb
)

target_link_options(platform_cpu_options INTERFACE
    "-mcpu=${ARCH_CPU}"
    -mthumb
)

add_library(platform_assert STATIC
	assert.c
)
add_library(platform::assert ALIAS platform_assert)

target_include_directories(platform_assert PUBLIC
	"$<BUILD_INTERFACE:${PLATFORM_ROOT}/include>"
)

target_link_libraries(platform_assert
	PUBLIC
		firmware::language
	PRIVATE
		platform::cpu_options
		firmware::options
)

add_library(platform_startup OBJECT
    reset.S
    vectors.S
)
add_library(platform::startup ALIAS platform_startup)

target_link_libraries(platform_startup PRIVATE
    platform::cpu_options
    firmware::options
    soc::device_headers
)
