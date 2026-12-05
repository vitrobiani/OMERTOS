#include "kernel/thread.h"
#include "kernel/sched.h"
#include "drivers/clock.h"
#include "drivers/usart.h"
#include "drivers/led.h"
#include "asm_functions/asm_functions.h"

static tcb_t t1;

void thread1(void *arg) {
    (void)arg;
    while (1) {
        asm_toggle_led();
        for (volatile int i = 0; i < 200000; i++) { }
    }
}

int main(void) {
    usart_init(9600);
    systick_init();
    init_blue_led();
    usart_write_string("booting...\n");
    thread_create(&t1, thread1, 0);
    scheduler_start(&t1);

    // uint32_t arr[3] = {1,2,3};
    // char result = asm_sum(arr, 3) + 48;

    while (1) {
        usart_write_byte('X'); 
        delay(1000);
    }
    return 0;
}

