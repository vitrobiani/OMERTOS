#include <stdint.h>

/* STM32WB55 register addresses (from RM0434).
 * Doing raw pointers so we don't need core_cm4.h / system_stm32wbxx.h.
 * Swap to #include "stm32wb55xx.h" once you grab those headers. */
#define RCC_AHB2ENR  (*(volatile uint32_t*)0x5800004CUL)  /* bit 1 = GPIOBEN */
#define GPIOB_MODER  (*(volatile uint32_t*)0x48000400UL)  /* 2 bits per pin */
#define GPIOB_ODR    (*(volatile uint32_t*)0x48000414UL)  /* 1 bit per pin  */

#define LED_PIN 5  /* LD1 (blue) = PB5 on Nucleo-WB55RG */

static void delay(volatile uint32_t n) {
    while (n--) {
        __asm__ volatile ("nop");
    }
}

int main(void) {
    RCC_AHB2ENR |= (1U << 1);                       /* clock GPIOB */

    GPIOB_MODER &= ~(3U << (LED_PIN * 2));          /* clear mode bits */
    GPIOB_MODER |=  (1U << (LED_PIN * 2));          /* 01 = output    */

    while (1) {
        GPIOB_ODR ^= (1U << LED_PIN);
        delay(10000000);
    }
}
