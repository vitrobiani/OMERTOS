.syntax unified
.cpu cortex-m4
.thumb

.section .text

.global asm_add
.type   asm_add, %function
asm_add:
    @ TODO: one instruction + BX LR
    ADD R0, R0, R1
    BX LR
.size   asm_add, .-asm_add


.global asm_sum
.type   asm_sum, %function
asm_sum:
    CBZ R1, return_sum
    AND R2, R2, #0x0

inc_loop:
    LDR R3, [R0], #4
    ADD R2, R3, R2
    SUBS R1, R1, #1
    BNE inc_loop

return_sum:
    MOV R0, R2
    BX      LR
.size   asm_sum, .-asm_sum

