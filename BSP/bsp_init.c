/*!
    \file    bsp_init.c
    \brief   板级外设统一初始化
*/

#include "bsp_init.h"
#include "bsp_led.h"
#include "bsp_key.h"
#include "bsp_uart.h"
#include "bsp_spi.h"
#include "bsp_i2c.h"

void bsp_init(void)
{
    bsp_led_init();
    bsp_key_init();
    bsp_uart_init();
    bsp_spi_init();
    bsp_i2c_init();
}
