#include "usart.h"
#include <stdint.h>
#include "string_utils.h"


void usart_init(uint32_t br) {
    enable_usart_clock();
    GPIOB_MODER = (GPIOB_MODER & ~(0xF << 12)) | (0xA << 12);   // put both pb7 and 6 in AF mode
    GPIOB_AFRL =  (GPIOB_AFRL & ~(0xFF << 24)) | (0x77 << 24);  // configure their AF to be 7 (which is usart)
    USART1_BRR |= SystemCoreClock / br;
    USART1_CR1 |= (1U << 0) | (1U << 3) | (1U << 2);
}

void usart_write_byte(char c) {
    while (!(USART1_ISR & (1U << 7))) { }
    USART1_TDR = c;
}

void usart_write_string(char* str) {
    if (!str) return;
    uint32_t len = string_length(str);
    for (uint32_t i = 0; i < len; i++) {
        usart_write_byte(str[i]);
    }
}

char usart_read_byte(void) {
    while (!(USART1_ISR & (1U << 5))) { }
    char rcv = USART1_RDR;
    return rcv;
}

static char rcv_str[MAX_RCV_SIZE];

void rcv_str_flush(void) {
    for (int i = 0; i < MAX_RCV_SIZE; i++) {
        rcv_str[i] = 0;
    }
}

char* usart_read_string(void) {
    rcv_str_flush();
    uint16_t count = 0;
    char c;
    do {
        c = usart_read_byte();
        string_append(rcv_str, c);
        count++;
    }while (c != '\r' && c != '\n' && count <= MAX_RCV_SIZE);
    string_append(rcv_str, '\n');
    return rcv_str;
}


