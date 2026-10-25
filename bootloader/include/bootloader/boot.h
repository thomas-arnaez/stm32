#pragma once

#include <stdint.h>

typedef struct boot_memory_region {
	uintptr_t origin;
	uintptr_t length;
} boot_memory_region;

typedef struct boot_config {
	boot_memory_region app_rom;
	boot_memory_region app_ram;
} boot_config;

static inline uintptr_t boot_memory_region_end(boot_memory_region region) {
	return region.origin + region.length;
}

/*
 * Enter a raw Cortex-M image, or stop with a debugger-visible boot_status.
 * config must be non-null and contain trusted, nonempty regions with
 * representable end addresses.
 * app_rom begins with a device-aligned vector table in readable flash;
 * app_ram is the application's writable RAM window for its initial stack.
 * Call from privileged Thread mode using MSP and the reset-state hardware baseline.
 */
[[noreturn]] void boot_run(const boot_config *config);
