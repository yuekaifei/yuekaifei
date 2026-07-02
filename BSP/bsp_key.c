/*!
    \file    bsp_key.c
    \brief   按键驱动实现 (PB12/PB13/PB14)
*/

#include "bsp_key.h"
#include "bsp_board.h"

static const uint32_t s_key_pins[KEY_ID_MAX] = {
    KEY1_GPIO_PIN,
    KEY2_GPIO_PIN,
    KEY3_GPIO_PIN
};

void bsp_key_init(void)
{
    rcu_periph_clock_enable(KEY_GPIO_RCU);
    gpio_init(KEY1_GPIO_PORT, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ,
              KEY1_GPIO_PIN | KEY2_GPIO_PIN | KEY3_GPIO_PIN);
}

uint8_t bsp_key_is_pressed(key_id_t key)
{
    if(key >= KEY_ID_MAX) {
        return 0U;
    }

    return (gpio_input_bit_get(KEY1_GPIO_PORT, s_key_pins[key]) == RESET) ? 1U : 0U;
}
