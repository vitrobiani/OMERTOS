#ifndef ASM_FUNC
#define ASM_FUNC
#include <stdint.h>

extern void asm_toggle_led(void);
extern uint32_t asm_add(uint32_t a, uint32_t b);
extern uint32_t asm_sum(const uint32_t *arr, uint32_t n);

#endif // !ASM_FUNC

