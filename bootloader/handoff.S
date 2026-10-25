.syntax unified
.thumb

.equ SYSTICK_CTRL, 0xE000E010
.equ SYSTICK_LOAD, 0xE000E014
.equ SYSTICK_VAL,  0xE000E018

.equ ICTR, 		0xE000E004
.equ NVIC_ICER, 0xE000E180
.equ NVIC_ICPR, 0xE000E280

.equ SCB_ICSR, 0xE000ED04
.equ SCB_VTOR, 0xE000ED08
.equ ICSR_PENDSTCLR, (1 << 25)
.equ ICSR_PENDSVCLR, (1 << 27)

.section .text.boot_handoff, "ax", %progbits
.balign 4

.global boot_handoff
.type boot_handoff, %function
.thumb_func

boot_handoff:
	/* Mask configurable exceptions during the handoff */
	cpsid i
	
	/* Stop SysTick and clear its timer state. */
	movs r4, #0

	ldr r3, =SYSTICK_CTRL
	str r4, [r3]

	ldr r3, =SYSTICK_LOAD
	str r4, [r3]

	ldr r3, =SYSTICK_VAL
	str r4, [r3]

	dsb

	/* Determine the number of 32-interrupt groups. */
	ldr r3, =ICTR
	ldr r5, [r3]
	and r5, r5, #0xF
	adds r5, r5, #1

	ldr r3, =NVIC_ICER
	ldr r4, =NVIC_ICPR

	movs r6, #0
	mvns r6, r6

.Lclear_nvic:
	str r6, [r3], #4
	str r6, [r4], #4

	subs r5, r5, #1
	bne .Lclear_nvic

	/* Clear pending SysTick and PendSV exceptions */
	ldr r3, =SCB_ICSR
	ldr r4, =(ICSR_PENDSTCLR | ICSR_PENDSVCLR)
	str r4, [r3]
	dsb

	/* Establish the application's CPU execution state */
	movs r3, #0
	msr basepri, r3
	msr faultmask, r3
	msr control, r3

	isb

	/* Select the application's vector table */
	ldr r3, =SCB_VTOR
	str r0, [r3]
	dsb
	isb

	/* Enter the application's Reset_Handler using its stack. */
	msr msp, r1
	bx r2

.size boot_handoff, . - boot_handoff
.ltorg
