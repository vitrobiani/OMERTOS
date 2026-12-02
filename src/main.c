#include <stdint.h>
#include "clock.h"

#define RCC_AHB2ENR  (*(volatile uint32_t*)0x5800004CUL)
#define GPIOB_MODER  (*(volatile uint32_t*)0x48000400UL)
#define GPIOB_ODR    (*(volatile uint32_t*)0x48000414UL)

#define LED_PIN 5  


int main(void) {

    RCC_AHB2ENR |= (1U << 1);

    GPIOB_MODER &= ~(3U << (LED_PIN * 2));
    GPIOB_MODER |=  (1U << (LED_PIN * 2));

    while (1) {
        set_system_clock(e100KHZ);
        GPIOB_ODR ^= (1U << LED_PIN);
        delay(1000);
        set_system_clock(e32MHZ);
        GPIOB_ODR ^= (1U << LED_PIN);
        delay(1000);
        set_system_clock(e48MHZ);
        GPIOB_ODR ^= (1U << LED_PIN);
        delay(1000);
    }
}
