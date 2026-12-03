#include "led.h"

void init_blue_led(void) {
    RCC_AHB2ENR |= (1U << 1);
    GPIOB_MODER &= ~(3U << (LED_PIN * 2));
    GPIOB_MODER |=  (1U << (LED_PIN * 2));
}

void toggle_blue_led(void) {
    GPIOB_ODR ^= (1U << LED_PIN);
}
