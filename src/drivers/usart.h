#ifndef USART
#define USART
#include "clock.h"
#include "../utils/string_utils.h"
#include <stdint.h>

#define MAX_RCV_SIZE 200

#define GPIOB_BASE    0x48000400
#define GPIOB_MODER   (*(volatile uint32_t *)(GPIOB_BASE + 0x00))
#define GPIOB_AFRL    (*(volatile uint32_t *)(GPIOB_BASE + 0x20))

#define USART_BASE 0x40013800
#define USART1_CR1   (*(volatile uint32_t *)(USART_BASE + 0x00))
#define USART1_BRR   (*(volatile uint32_t *)(USART_BASE + 0x0C))
#define USART1_ISR   (*(volatile uint32_t *)(USART_BASE + 0x1C))
#define USART1_RDR   (*(volatile uint32_t *)(USART_BASE + 0x24))
#define USART1_TDR   (*(volatile uint32_t *)(USART_BASE + 0x28))

void usart_init(uint32_t br);
void usart_write_byte(char c);
void usart_write_string(char* str);
char usart_read_byte(void);
void rcv_str_flush(void); 
char* usart_read_string(void);

#endif // !USART
