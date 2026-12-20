#include "stm32f4xx.h"

static void delay_ms(uint32_t ms) {
    for (uint32_t i = 0U; i < ms; i++) {
        volatile uint32_t count = 1600U;
        while (count > 0U) {
            count--;
        }
    }
}

int main(void) {
    /* 1. Enable AHB1 clock for GPIOA (GPIOAEN = bit 0) */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    (void)RCC->AHB1ENR;

    /* 2. PA5 -> MODER bits 11:10: clear first, then set 01 (general purpose output) */
    GPIOA->MODER &= ~(0x3U << (5U * 2U));
    GPIOA->MODER |=  (0x1U << (5U * 2U));

    while (1) {
        /* Active-high LED (LD2): PA5 high = ON, PA5 low = OFF */
        GPIOA->BSRR = (1U << 5U);
        delay_ms(500U)

        GPIOA->BSRR = (1U << (5U + 16U));
        delay_ms(500U)
    }
}
