/*!
    \file    bsp_led.c
    \brief   LED 驱动实现 (PB11)
*/

#include "bsp_led.h"
#include "bsp_board.h"

void bsp_led_init(void)
{
    rcu_periph_clock_enable(LED_GPIO_RCU);
    gpio_init(LED_GPIO_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, LED_GPIO_PIN);
    gpio_bit_reset(LED_GPIO_PORT, LED_GPIO_PIN);
}

void bsp_led_on(void)
{
    gpio_bit_set(LED_GPIO_PORT, LED_GPIO_PIN);
}

void bsp_led_off(void)
{
    gpio_bit_reset(LED_GPIO_PORT, LED_GPIO_PIN);
}

void bsp_led_toggle(void)
{
    if(gpio_output_bit_get(LED_GPIO_PORT, LED_GPIO_PIN) == SET) {
        gpio_bit_reset(LED_GPIO_PORT, LED_GPIO_PIN);
    } else {
        gpio_bit_set(LED_GPIO_PORT, LED_GPIO_PIN);
    }
}
