/*!
    \file    systick.c
    \brief   SysTick 1ms 时基
*/

#include "gd32f30x.h"
#include "systick.h"

volatile static uint32_t s_delay_ms;
volatile static uint32_t s_tick_ms;

void systick_config(void)
{
    if(SysTick_Config(SystemCoreClock / 1000U)) {
        while(1) {
        }
    }
    NVIC_SetPriority(SysTick_IRQn, 0x00U);
}

void delay_1ms(uint32_t count)
{
    s_delay_ms = count;
    while(0U != s_delay_ms) {
    }
}

uint32_t systick_get_ms(void)
{
    return s_tick_ms;
}

void systick_on_tick(void)
{
    s_tick_ms++;
    if(0U != s_delay_ms) {
        s_delay_ms--;
    }
}
