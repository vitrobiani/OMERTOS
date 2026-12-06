#include "sched.h"

static tcb_t *tcbs[TCB_AMOUNT];
tcb_t *current;
static uint32_t idx = 0;
static uint32_t tally = 0;

void pendsv_init(void) {                                                            
  SCB_SHPR3 |= (0xFFU << 16);
}

void scheduler_next(void) {
    current = tcbs[(++idx) % TCB_AMOUNT];
}

void scheduler_register(tcb_t *t) {
    if (tally >= TCB_AMOUNT) {
        return;
    }
    tcbs[tally++] = t;
}

void thread_create_reg(tcb_t *tcb, thread_fn_t entry, void *arg) {
    thread_create(tcb, entry, arg);
    scheduler_register(tcb);
}
