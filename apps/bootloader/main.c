#include <bootloader/boot.h>
#include "layout.h"

int main(void) {
	boot_run(&BOOT_CONFIG);
}
