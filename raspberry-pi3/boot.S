.section .text.boot
.global _start
.type _start, %function
_start:
    mrs x0, mpidr_el1
    and x0, x0, #3
    cbz x0, 1f
0:  wfe
    b 0b
1:
    ldr x0, =__stack_top
    mov sp, x0
    mrs x0, CurrentEL
    cmp x0, #8
    b.ne 2f
    mov x0, #(1 << 31)
    msr hcr_el2, x0
    mov x0, #0x3c5
    msr spsr_el2, x0
    adr x0, 2f
    msr elr_el2, x0
    eret
2:
    bl kernel_main
3:  wfe
    b 3b
.size _start, . - _start
.section .bss
.align 12
.skip 16384
.global __stack_top
__stack_top:
