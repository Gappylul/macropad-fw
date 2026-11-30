#include <stdint.h>
#include "board.h"

extern uint32_t _estack, _sidata, _sdata, _edata, _sbss, _ebss;
int main(void);

void Reset_Handler(void) {
    SCB->CPACR |= (0xFU << 20);
    __DSB(); __ISB();

    uint32_t *src = &_sidata, *dst = &_sdata;
    while (dst < &_edata) *dst++ = *src++;
    for (dst = &_sbss; dst < &_ebss; ) *dst++ = 0;

    main();
    while (1);
}

void Default_Handler(void) { while (1); }
#define WEAK_DEFAULT __attribute__((weak, alias("Default_Handler")))

void NMI_Handler(void)        WEAK_DEFAULT;
void HardFault_Handler(void)  WEAK_DEFAULT;
void MemManage_Handler(void)  WEAK_DEFAULT;
void BusFault_Handler(void)   WEAK_DEFAULT;
void UsageFault_Handler(void) WEAK_DEFAULT;
void SVC_Handler(void)        WEAK_DEFAULT;
void DebugMon_Handler(void)   WEAK_DEFAULT;
void PendSV_Handler(void)     WEAK_DEFAULT;
void SysTick_Handler(void)    WEAK_DEFAULT;

void USB_HP_IRQHandler(void)     WEAK_DEFAULT;
void USB_LP_IRQHandler(void)     WEAK_DEFAULT;
void USBWakeUp_IRQHandler(void)  WEAK_DEFAULT;

void EXTI0_IRQHandler(void)     WEAK_DEFAULT;
void EXTI1_IRQHandler(void)     WEAK_DEFAULT;
void EXTI2_IRQHandler(void)     WEAK_DEFAULT;
void EXTI3_IRQHandler(void)     WEAK_DEFAULT;
void EXTI4_IRQHandler(void)     WEAK_DEFAULT;
void EXTI9_5_IRQHandler(void)   WEAK_DEFAULT;
void EXTI15_10_IRQHandler(void) WEAK_DEFAULT;

typedef void (*pFunc)(void);
#define NUM_IRQS 102

#pragma GCC diagnostic ignored "-Woverride-init"
__attribute__((section(".isr_vector"), used))
const pFunc vector_table[16 + NUM_IRQS] = {
    [0 ... 16 + NUM_IRQS - 1] = Default_Handler,
    [0]  = (pFunc)&_estack,
    [1]  = Reset_Handler,
    [2]  = NMI_Handler,
    [3]  = HardFault_Handler,
    [4]  = MemManage_Handler,
    [5]  = BusFault_Handler,
    [6]  = UsageFault_Handler,
    [11] = SVC_Handler,
    [12] = DebugMon_Handler,
    [14] = PendSV_Handler,
    [15] = SysTick_Handler,

    [16 + EXTI0_IRQn]     = EXTI0_IRQHandler,
    [16 + EXTI1_IRQn]     = EXTI1_IRQHandler,
    [16 + EXTI2_IRQn]     = EXTI2_IRQHandler,
    [16 + EXTI3_IRQn]     = EXTI3_IRQHandler,
    [16 + EXTI4_IRQn]     = EXTI4_IRQHandler,
    [16 + EXTI9_5_IRQn]   = EXTI9_5_IRQHandler,
    [16 + EXTI15_10_IRQn] = EXTI15_10_IRQHandler,
    [16 + USB_HP_IRQn]    = USB_HP_IRQHandler,
    [16 + USB_LP_IRQn]    = USB_LP_IRQHandler,
    [16 + USBWakeUp_IRQn] = USBWakeUp_IRQHandler,
};