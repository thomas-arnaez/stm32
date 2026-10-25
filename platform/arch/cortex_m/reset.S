/*
 * Entry requires privileged Thread mode using a valid, 8-byte-aligned MSP.
 * The linker supplies word-aligned .data/.bss bounds and a .data load address
 * with the same alignment.
 * The region end symbols are exclusive.
 */
.syntax unified
.thumb

.equ SCB_VTOR, 0xE000ED08

.extern main

.section .text.Reset_Handler, "ax", %progbits
.balign 4

.global Reset_Handler
.type Reset_Handler, %function
.thumb_func

Reset_Handler:
    /* Mask normal interrupts during initialization. */
    cpsid i

    /* Select this image's vector table. */
    ldr r0, =__vector_table
    ldr r1, =SCB_VTOR
    str r0, [r1]
    dsb
    isb

    /* Copy initialized data from flash to RAM. */
    ldr r0, =__data_load
    ldr r1, =__data_start
    ldr r2, =__data_end

.Lcopy_data:
    cmp r1, r2
    bhs .Ldata_done

    ldr r3, [r0], #4
    str r3, [r1], #4

    b .Lcopy_data

.Ldata_done:
    /* Zero the BSS region. */
    ldr r0, =__bss_start
    ldr r1, =__bss_end
    movs r2, #0

.Lclear_bss:
    cmp r0, r1
    bhs .Lbss_done

    str r2, [r0], #4
    b .Lclear_bss

.Lbss_done:
    /* Enter the application with normal interrupts unmasked. */
    cpsie i
    bl main

.Lmain_returned:
    b .Lmain_returned

.size Reset_Handler, . - Reset_Handler
