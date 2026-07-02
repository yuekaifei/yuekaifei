/*!
    \file    bsp_spi.h
    \brief   SPI 驱动接口
*/

#ifndef BSP_SPI_H
#define BSP_SPI_H

#include <stdint.h>

void bsp_spi_init(void);
uint8_t bsp_spi_transfer_byte(uint8_t data);

#endif /* BSP_SPI_H */
