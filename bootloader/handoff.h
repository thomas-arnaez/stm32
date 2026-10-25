#pragma once

#include <stdint.h>

[[noreturn]] void boot_handoff(
	uintptr_t vector_base,
	uint32_t initial_msp,
	uint32_t reset_entry);
