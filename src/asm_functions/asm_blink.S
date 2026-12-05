.syntax unified
.cpu cortex-m4
.thumb

.section .text

.global asm_toggle_led
.type   asm_toggle_led, %function
asm_toggle_led:
    LDR R0, =0x48000414
    LDR R1, [R0]
    EOR R1, R1, 0x20
    STR R1, [R0]
    BX      LR
.size   asm_toggle_led, .-asm_toggle_led

