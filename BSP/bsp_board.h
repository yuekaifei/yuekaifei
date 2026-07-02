/*!
    \file    bsp_board.h
    \brief   TPM 测油仪板级引脚定义（GD32F303CCT6A，依据原理图）
*/

#ifndef BSP_BOARD_H
#define BSP_BOARD_H

#include "gd32f30x.h"

/* MCU: GD32F303CCT6A, LQFP48, 256KB Flash, 48KB SRAM */

/* 外部 8MHz HSE 晶振 (PD0/PD1) */
#define BOARD_HSE_FREQ_HZ           8000000U

/* LED - PB11 */
#define LED_GPIO_PORT               GPIOB
#define LED_GPIO_PIN                GPIO_PIN_11
#define LED_GPIO_RCU                RCU_GPIOB

/* 按键 - PB12/PB13/PB14，上拉输入，按下为低电平 */
#define KEY1_GPIO_PORT              GPIOB
#define KEY1_GPIO_PIN               GPIO_PIN_12
#define KEY2_GPIO_PORT              GPIOB
#define KEY2_GPIO_PIN               GPIO_PIN_13
#define KEY3_GPIO_PORT              GPIOB
#define KEY3_GPIO_PIN               GPIO_PIN_14
#define KEY_GPIO_RCU                RCU_GPIOB

/* UART1 - PA2(TX1) / PA3(RX1) */
#define UART1_PERIPH                USART1
#define UART1_GPIO_PORT             GPIOA
#define UART1_TX_PIN                GPIO_PIN_2
#define UART1_RX_PIN                GPIO_PIN_3
#define UART1_GPIO_RCU              RCU_GPIOA
#define UART1_RCU                   RCU_USART1
#define UART1_BAUDRATE              115200U

/* UART2 - PA9(TX2) / PA10(RX2) */
#define UART2_PERIPH                USART0
#define UART2_GPIO_PORT             GPIOA
#define UART2_TX_PIN                GPIO_PIN_9
#define UART2_RX_PIN                GPIO_PIN_10
#define UART2_GPIO_RCU              RCU_GPIOA
#define UART2_RCU                   RCU_USART0
#define UART2_BAUDRATE              115200U

/* SPI - PA5(SCK) / PA6(MISO) / PA7(MOSI) */
#define SPI_PERIPH                  SPI0
#define SPI_GPIO_PORT               GPIOA
#define SPI_SCK_PIN                 GPIO_PIN_5
#define SPI_MISO_PIN                GPIO_PIN_6
#define SPI_MOSI_PIN                GPIO_PIN_7
#define SPI_GPIO_RCU                RCU_GPIOA
#define SPI_RCU                     RCU_SPI0

/* I2C - PB6(SCL) / PB7(SDA)，外部 4.7k 上拉 */
#define I2C_PERIPH                  I2C0
#define I2C_GPIO_PORT               GPIOB
#define I2C_SCL_PIN                 GPIO_PIN_6
#define I2C_SDA_PIN                 GPIO_PIN_7
#define I2C_GPIO_RCU                RCU_GPIOB
#define I2C_RCU                     RCU_I2C0
#define I2C_SPEED                   400000U

/* SWD 调试接口 - PA13(SWDIO) / PA14(SWCLK)，由调试器自动配置 */

#endif /* BSP_BOARD_H */
