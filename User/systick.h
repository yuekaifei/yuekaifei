/*!
    \file    systick.h
    \brief   SysTick 定时器接口
*/

#ifndef SYSTICK_H
#define SYSTICK_H

#include <stdint.h>

void systick_config(void);
void delay_1ms(uint32_t count);
uint32_t systick_get_ms(void);
void systick_on_tick(void);

#endif /* SYSTICK_H */
