local dap = require("dap")

assert(
    dap.adapters.gdb,
    "The machine configuration has not registered the GDB adapter"
)

-- Resolve the project root from this file's location.
local source = debug.getinfo(1, "S").source:sub(2)
local root = vim.fn.fnamemodify(source, ":p:h")

dap.configurations.c = {
    {
        name = "STM32F756 UART: Attach to OpenOCD",
        type = "gdb",
        request = "attach",
        target = "localhost:3333",
        program = root .. "/build/uart-debug/uart.elf",
    },
    {
        name = "STM32F756 bootloader: Attach to OpenOCD",
        type = "gdb",
        request = "attach",
        target = "localhost:3333",
        program = root .. "/build/bootloader-debug/bootloader.elf",
    }
}

dap.configurations.asm = dap.configurations.c
