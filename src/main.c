#include "kernel/thread.h"
#include "kernel/sched.h"
#include "drivers/clock.h"
#include "drivers/usart.h"
#include "drivers/led.h"
#include "asm_functions/asm_functions.h"

static tcb_t t1, t2;

void thread1(void *arg) {
    (void)arg;
    while (1) {
        usart_write_byte('A');
        for (volatile int i = 0; i < 100000; i++) { }
        yield();
    }
}

void thread2(void *arg) {
    (void)arg;
    while (1) {
        usart_write_byte('B');
        asm_toggle_led();
        for (volatile int i = 0; i < 100000; i++) { }
        yield();
    }
}

int main(void) {
    usart_init(9600);
    systick_init();
    init_blue_led();
    pendsv_init();

    usart_write_string("booting...\n");
    thread_create_reg(&t1, thread1, 0);
    thread_create_reg(&t2, thread2, 0);
    scheduler_start(&t1);

    while (1) { usart_write_byte('X'); delay(1000); }
}
