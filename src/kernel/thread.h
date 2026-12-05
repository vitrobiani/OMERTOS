#ifndef THREAD_H
#define THREAD_H
#include <stdint.h>

#define STACK_SIZE 256
#define SCB_ICSR  (*(volatile uint32_t *)0xE000ED04UL)                              

typedef void (*thread_fn_t)(void *arg);
typedef struct {
    uint32_t *sp;
    uint32_t stack[STACK_SIZE];
} tcb_t;

void yield(void);
void thread_create(tcb_t *tcb, thread_fn_t entry, void *arg);

#endif // !THREAD_H
