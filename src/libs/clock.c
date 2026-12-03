#include "clock.h"

const uint32_t eMSIRANGE_HZ[NumOfHz] = {
    100000, 200000, 400000, 800000, 1000000, 2000000, 4000000, 8000000, 16000000, 24000000, 32000000, 48000000
};
uint32_t SystemCoreClock = 4000000;
volatile uint32_t ticks = 0;

void systick_init(void) {
    SYSTICK_LOAD = (SystemCoreClock / 1000) - 1;
    SYSTICK_VAL  = 0;
    SYSTICK_CTRL = 0x7;
}

void SysTick_Handler(void) {ticks++;}

void set_system_clock(eMSIRANGE new_hz) {
    SYSTICK_CTRL = 0;
    RCC_CR = (RCC_CR & ~(0xFU << 4)) | (new_hz << 4) ;
    SystemCoreClock = eMSIRANGE_HZ[new_hz];
    systick_init();
}

void enable_usart_clock(void) {
    RCC_APB2ENR  |= (1 << 14);
}

void delay(uint32_t n) {
    uint32_t start_tick = ticks;
    while ((ticks - start_tick) < n) { }
}
