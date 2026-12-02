.section .multiboot
.align 8
.long 0xE85250D6
.long 0
.long 24
.long -(0xE85250D6 + 24)
.long 0
.long 8

.section .text
.global _start
.extern kernelmain
_start:
    cli
    mov $stack_top, %esp
    push %eax
    push %ebx
    call kernelmain
hang:
    hlt
    jmp hang

.section .bss
.align 16
.skip 16384
stack_top:
