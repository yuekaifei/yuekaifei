/*!
    \file    app_tpm.c
    \brief   TPM 测油仪应用层框架
*/

#include "app_tpm.h"
#include "bsp_led.h"
#include "bsp_key.h"
#include "bsp_uart.h"
#include "systick.h"

void app_tpm_init(void)
{
    bsp_uart_send_string(BSP_UART_PORT_1, "TPM Oil Meter Ready\r\n");
    bsp_uart_send_string(BSP_UART_PORT_2, "TPM Oil Meter Ready\r\n");
}

void app_tpm_process(void)
{
    static uint32_t last_blink_ms = 0U;
    uint32_t now = systick_get_ms();

    /* 运行指示灯：1Hz 闪烁 */
    if((now - last_blink_ms) >= 500U) {
        last_blink_ms = now;
        bsp_led_toggle();
    }

    /* 按键事件占位：后续接入测油业务流程 */
    if(bsp_key_is_pressed(KEY_ID_1)) {
        bsp_uart_send_string(BSP_UART_PORT_1, "KEY1 pressed\r\n");
        delay_1ms(200U);
    }
    if(bsp_key_is_pressed(KEY_ID_2)) {
        bsp_uart_send_string(BSP_UART_PORT_1, "KEY2 pressed\r\n");
        delay_1ms(200U);
    }
    if(bsp_key_is_pressed(KEY_ID_3)) {
        bsp_uart_send_string(BSP_UART_PORT_1, "KEY3 pressed\r\n");
        delay_1ms(200U);
    }
}
