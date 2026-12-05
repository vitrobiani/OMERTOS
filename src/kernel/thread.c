#include "thread.h"

void yield(void) {
    SCB_ICSR = (1U << 28);
}

static void thread_exit(void) {
    while (1);
}

void thread_create(tcb_t *tcb, thread_fn_t entry, void *arg) {
    uint32_t *sp = &tcb->stack[STACK_SIZE];

    // xPSR, PC, LR, R12, R3, R2, R1, R0
    *(--sp) = 0x01000000;
    *(--sp) = (uint32_t) entry;
    *(--sp) = (uint32_t) thread_exit;
    *(--sp) = 0;
    *(--sp) = 0;
    *(--sp) = 0;
    *(--sp) = 0;
    *(--sp) = (uint32_t) arg;
    
    // R4–R11
    *(--sp) = 0;
    *(--sp) = 0;
    *(--sp) = 0;
    *(--sp) = 0;
    *(--sp) = 0;
    *(--sp) = 0;
    *(--sp) = 0;
    *(--sp) = 0;

    tcb->sp = sp;
}
