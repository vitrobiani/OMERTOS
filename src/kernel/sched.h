#ifndef SCHED
#define SCHED
#include "thread.h"

#define TCB_AMOUNT 2
#define SCB_SHPR3  (*(volatile uint32_t *)0xE000ED20UL)                             

extern tcb_t *current;

void pendsv_init(void);
void scheduler_start(tcb_t *first);
void scheduler_next(void);
void scheduler_register(tcb_t *t);
void thread_create_reg(tcb_t *tcb, thread_fn_t entry, void *arg);

#endif // !SCHED
