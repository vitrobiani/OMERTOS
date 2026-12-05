#ifndef LED
#define LED
#include <stdint.h>
#include "usart.h"

#define RCC_AHB2ENR  (*(volatile uint32_t*)0x5800004CUL)
#define GPIOB_ODR    (*(volatile uint32_t*)0x48000414UL)

#define LED_PIN 5  

void init_blue_led(void);
void toggle_blue_led(void);

#endif // !LED

