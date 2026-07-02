/*!
    \file    bsp_uart.c
    \brief   UART1/UART2 驱动实现
*/

#include "bsp_uart.h"
#include "bsp_board.h"

void bsp_uart_init(void)
{
    /* UART1: USART1 @ PA2/PA3 */
    rcu_periph_clock_enable(UART1_GPIO_RCU);
    rcu_periph_clock_enable(UART1_RCU);
    gpio_init(UART1_GPIO_PORT, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, UART1_TX_PIN);
    gpio_init(UART1_GPIO_PORT, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, UART1_RX_PIN);
    usart_deinit(UART1_PERIPH);
    usart_baudrate_set(UART1_PERIPH, UART1_BAUDRATE);
    usart_word_length_set(UART1_PERIPH, USART_WL_8BIT);
    usart_stop_bit_set(UART1_PERIPH, USART_STB_1BIT);
    usart_parity_config(UART1_PERIPH, USART_PM_NONE);
    usart_hardware_flow_rts_config(UART1_PERIPH, USART_RTS_DISABLE);
    usart_hardware_flow_cts_config(UART1_PERIPH, USART_CTS_DISABLE);
    usart_receive_config(UART1_PERIPH, USART_RECEIVE_ENABLE);
    usart_transmit_config(UART1_PERIPH, USART_TRANSMIT_ENABLE);
    usart_enable(UART1_PERIPH);

    /* UART2: USART0 @ PA9/PA10 */
    rcu_periph_clock_enable(UART2_GPIO_RCU);
    rcu_periph_clock_enable(UART2_RCU);
    gpio_init(UART2_GPIO_PORT, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, UART2_TX_PIN);
    gpio_init(UART2_GPIO_PORT, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, UART2_RX_PIN);
    usart_deinit(UART2_PERIPH);
    usart_baudrate_set(UART2_PERIPH, UART2_BAUDRATE);
    usart_word_length_set(UART2_PERIPH, USART_WL_8BIT);
    usart_stop_bit_set(UART2_PERIPH, USART_STB_1BIT);
    usart_parity_config(UART2_PERIPH, USART_PM_NONE);
    usart_hardware_flow_rts_config(UART2_PERIPH, USART_RTS_DISABLE);
    usart_hardware_flow_cts_config(UART2_PERIPH, USART_CTS_DISABLE);
    usart_receive_config(UART2_PERIPH, USART_RECEIVE_ENABLE);
    usart_transmit_config(UART2_PERIPH, USART_TRANSMIT_ENABLE);
    usart_enable(UART2_PERIPH);
}

static uint32_t uart_get_periph(bsp_uart_port_t port)
{
    return (port == BSP_UART_PORT_1) ? UART1_PERIPH : UART2_PERIPH;
}

void bsp_uart_send_byte(bsp_uart_port_t port, uint8_t data)
{
    uint32_t usart_periph = uart_get_periph(port);

    usart_data_transmit(usart_periph, data);
    while(RESET == usart_flag_get(usart_periph, USART_FLAG_TBE)) {
    }
}

void bsp_uart_send_string(bsp_uart_port_t port, const char *str)
{
    while((str != 0) && (*str != '\0')) {
        bsp_uart_send_byte(port, (uint8_t)(*str));
        str++;
    }
}
