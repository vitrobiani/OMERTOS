#ifndef SCHED
#define SCHED
#include "thread.h"

extern tcb_t *current;
void scheduler_start(tcb_t *first);

#endif // !SCHED
