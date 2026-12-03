#include "libs/clock.h"
#include "libs/usart.h"
#include "libs/led.h"


int main(void) {
    usart_init(9600);
    systick_init();
    init_blue_led();

    while (1) {
        char* rcv = usart_read_string();
        usart_write_string(rcv); 
        toggle_blue_led();
        delay(200);
    }
    return 0;
}

