/*!
    \file    bsp_key.h
    \brief   按键驱动接口
*/

#ifndef BSP_KEY_H
#define BSP_KEY_H

#include <stdint.h>

typedef enum {
    KEY_ID_1 = 0,
    KEY_ID_2,
    KEY_ID_3,
    KEY_ID_MAX
} key_id_t;

void bsp_key_init(void);
uint8_t bsp_key_is_pressed(key_id_t key);

#endif /* BSP_KEY_H */
