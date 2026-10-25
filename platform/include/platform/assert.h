#pragma once

#include <stdint.h>

[[noreturn]] void platform_assert_fail(
	const char* expression,
	const char* file,
	const char* function,
	uint32_t line
);

#define ASSERT(condition)                                      		   			   \
    do {                                                                		   \
        if (!(condition)) {                                             		   \
            platform_assert_fail(#condition, __FILE__, __func__, __LINE__);        \
        }                                                               		   \
    } while (0)
