.syntax unified
.cpu cortex-m3
.thumb

.section .isr_vector,"a",%progbits
.word 0x20010000
.word Reset_Handler
.rept 13
.word Default_Handler
.endr
.word SysTick_Handler

.section .text
.global Reset_Handler
.thumb_func
Reset_Handler:
    bl main
1:
    b 1b

.thumb_func
Default_Handler:
    b Default_Handler
