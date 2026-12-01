#include <stdint.h>
extern uint32_t _sidata;  
extern uint32_t _sdata;   
extern uint32_t _edata;   
extern uint32_t _sbss;    
extern uint32_t _ebss;    
extern uint32_t _estack;  


void Default_Handler(void) {
    while (1); 
}

int main();
void NMI_Handler(void)          __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)    __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void)    __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void)     __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void)          __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void)     __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)       __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void)      __attribute__((weak, alias("Default_Handler")));


void Reset_Handler(void) {
    uint32_t* src = &_sidata;
    uint32_t* dst = &_sdata;
    uint32_t* end = &_edata;
    while (dst < end) {
        *dst++ = *src++;
    }

    dst = &_sbss;
    end = &_ebss;
    while (dst < end) {
        *dst++ = 0;
    }

    main();

    while (1);
}

typedef void (*vector_t)(void);

__attribute__((section(".isr_vector"), used))
const vector_t vector_table[] = {
    (vector_t)&_estack,
    Reset_Handler,
    NMI_Handler,           
    HardFault_Handler,     
    MemManage_Handler,     
    BusFault_Handler,      
    UsageFault_Handler,    
    0, 0, 0, 0,            
    SVC_Handler,           
    DebugMon_Handler,      
    0,                     
    PendSV_Handler,        
    SysTick_Handler,       
};
