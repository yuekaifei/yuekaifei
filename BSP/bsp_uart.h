/*!
    \file    bsp_uart.h
    \brief   UART 驱动接口
*/

#ifndef BSP_UART_H
#define BSP_UART_H

#include <stdint.h>

typedef enum {
    BSP_UART_PORT_1 = 0,
    BSP_UART_PORT_2,
    BSP_UART_PORT_MAX
} bsp_uart_port_t;

void bsp_uart_init(void);
void bsp_uart_send_byte(bsp_uart_port_t port, uint8_t data);
void bsp_uart_send_string(bsp_uart_port_t port, const char *str);

#endif /* BSP_UART_H */
