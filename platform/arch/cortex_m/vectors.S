.syntax unified
.thumb

.extern Reset_Handler

/* Weak aliases and their default handler must share this translation unit. */
.macro default_vector handler
    .word \handler
    .weak \handler
    .thumb_set \handler, Default_Handler
.endm

.section .isr_vector, "a", %progbits
.balign SOC_VECTOR_ALIGNMENT

.global g_pfnVectors
.type g_pfnVectors, %object

g_pfnVectors:
    /* Core vector entries 0-15. */
    .word __StackTop
    .word Reset_Handler
    default_vector NMI_Handler
    default_vector HardFault_Handler
    default_vector MemManage_Handler
    default_vector BusFault_Handler
    default_vector UsageFault_Handler

    .word 0                   /* Reserved: 7 */
    .word 0                   /* Reserved: 8 */
    .word 0                   /* Reserved: 9 */
    .word 0                   /* Reserved: 10 */

    default_vector SVC_Handler
    default_vector DebugMon_Handler
    .word 0                   /* Reserved: 13 */
    default_vector PendSV_Handler
    default_vector SysTick_Handler

#include <soc/irq_vectors.inc>

.size g_pfnVectors, . - g_pfnVectors

.section .text.Default_Handler, "ax", %progbits
.balign 4

.global Default_Handler
.type Default_Handler, %function
.thumb_func

Default_Handler:
    b .

.size Default_Handler, . - Default_Handler
