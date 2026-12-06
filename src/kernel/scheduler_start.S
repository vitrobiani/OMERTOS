.syntax unified
.cpu cortex-m4
.thumb

.section .text

.global scheduler_start
.type   scheduler_start, %function
scheduler_start:
    LDR R1, =current
    STR R0, [R1]
    LDR R0, [R0]
    LDMIA R0!, {R4-R11}
    MSR PSP, R0
    MOV R0, #0x02
    MSR CONTROL, R0
    ISB
    LDR LR, =0xFFFFFFFD
    BX    LR
.size   scheduler_start, .-scheduler_start

