#ifndef CLOCK
#define CLOCK
#include <stdint.h>

extern uint32_t SystemCoreClock;
extern volatile uint32_t ticks;

typedef enum {
    e100KHZ, e200KHZ, e400KHZ, e800KHZ, e1MHZ, e2MHZ, e4MHZ, e8MHZ, e16MHZ, e24MHZ, e32MHZ, e48MHZ, NumOfHz
} eMSIRANGE;

extern const uint32_t eMSIRANGE_HZ[NumOfHz];

#define RCC_BASE      0x58000000UL
#define RCC_CR        (*(volatile uint32_t *)(RCC_BASE + 0x00))
#define RCC_APB2ENR   (*(volatile uint32_t *)(RCC_BASE + 0x60))


#define SYSTICK_BASE  0xE000E010UL
#define SYSTICK_CTRL  (*(volatile uint32_t *)(SYSTICK_BASE + 0x00))
#define SYSTICK_LOAD  (*(volatile uint32_t *)(SYSTICK_BASE + 0x04))
#define SYSTICK_VAL   (*(volatile uint32_t *)(SYSTICK_BASE + 0x08))

void systick_init(void);
void SysTick_Handler(void);
void set_system_clock(eMSIRANGE new_hz);
void enable_usart_clock(void);
void delay(uint32_t n);

#endif // !CLOCK
