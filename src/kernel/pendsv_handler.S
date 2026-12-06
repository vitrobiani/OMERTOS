.syntax unified
.cpu cortex-m4
.thumb

.section .text

.global PendSV_Handler
.type   PendSV_Handler, %function
PendSV_Handler:
    MRS R0, PSP
    STMDB R0!, {R4-R11}                                                           
    LDR R1, =current 
    LDR R2, [R1]
    STR R0, [R2]  @R0 holds the sp of the current tcb.

    PUSH {LR}
    BL scheduler_next
    POP {LR}

    LDR R1, =current
    LDR R2, [R1]
    LDR R0, [R2]
    LDMIA R0!, {R4-R11}                                                           
    MSR PSP, R0

    BX LR

.size   PendSV_Handler, .-PendSV_Handler

