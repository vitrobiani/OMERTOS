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

@ 1. Store R0 into the global current so the rest of the kernel knows who's running.
@ 2. Read tcb->sp (which is the first field of the struct — at offset 0). That's the address of the fake stack frame you built.
@ 3. Pop R4–R11 from that frame (8 words). Use LDMIA Rn!, {R4-R11} — the ! writes the updated address back to Rn, so after this instruction Rn points at the hardware block.
@ 4. Load PSP with that updated address. MSR PSP, Rn.
@ 5. Switch the active stack to PSP by writing bit 1 (SPSEL) of the CONTROL register. Value = 0x02. After a CONTROL write, emit ISB (instruction synchronization barrier — flushes the pipeline so the new mode is in effect before the next instruction).
@ 6. Load LR with the magic constant 0xFFFFFFFD (EXC_RETURN "to thread mode, use PSP").
@ 7. BX LR. Hardware pops the hardware frame (R0–R3, R12, LR, PC, xPSR) from PSP, sees the Thumb bit in xPSR, and resumes execution at the popped PC — which is your thread1.
