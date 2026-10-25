#include <stdint.h>

#include <bootloader/boot.h>
#include "handoff.h"

typedef enum {
	BOOT_CHECKING_IMAGE,
	BOOT_BAD_STACK,
	BOOT_BAD_RESET,
	BOOT_ENTERING_APPLICATION
} boot_status_t;

volatile boot_status_t boot_status;

[[noreturn]] static void boot_stop(boot_status_t status) {
	boot_status = status;

	__asm volatile("cpsid i" ::: "memory");

	for (;;) {
		__asm volatile("nop");
	}
}

[[noreturn]] void boot_run(const boot_config *config) {
	const boot_memory_region app_rom = config->app_rom;
	const boot_memory_region app_ram = config->app_ram;

	boot_status = BOOT_CHECKING_IMAGE;

	const volatile uint32_t* const app_vectors =
		(const volatile uint32_t*)app_rom.origin;

	const uint32_t initial_msp = app_vectors[0];
	const uint32_t reset_entry = app_vectors[1];

	if ((initial_msp & 7u) != 0u ||
		initial_msp <= app_ram.origin ||
		initial_msp > boot_memory_region_end(app_ram)) {
		boot_stop(BOOT_BAD_STACK);
	}

	const uintptr_t reset_address = reset_entry & ~1u;

	if ((reset_entry & 1u) == 0u ||
		reset_address < app_rom.origin ||
		reset_address >= boot_memory_region_end(app_rom)) {
		boot_stop(BOOT_BAD_RESET);
	}

	boot_status = BOOT_ENTERING_APPLICATION;

	boot_handoff(
		app_rom.origin,
		initial_msp,
		reset_entry);
}
