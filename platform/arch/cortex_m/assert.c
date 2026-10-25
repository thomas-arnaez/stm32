#include <platform/assert.h>

#include <stdint.h>

typedef struct {
	const char* expression;
	const char* file;
	const char* function;
	uint32_t 	line;
} platform_assert_info_t;

volatile platform_assert_info_t platform_assert_info;

[[noreturn]] void platform_assert_fail(
	const char* expression,
	const char* file,
	const char* function,
	uint32_t line) {
	__asm volatile("cpsid i" ::: "memory");

	platform_assert_info = (platform_assert_info_t){
		.expression = expression,
		.file = file,
		.function = function,
		.line = line
	};

	for (;;) {
		__asm volatile("nop");
	}
}
