/*!
    \file    bsp_led.h
    \brief   LED 驱动接口
*/

#ifndef BSP_LED_H
#define BSP_LED_H

#include <stdint.h>

void bsp_led_init(void);
void bsp_led_on(void);
void bsp_led_off(void);
void bsp_led_toggle(void);

#endif /* BSP_LED_H */
