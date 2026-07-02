/*!
    \file    bsp_spi.c
    \brief   SPI0 驱动实现 (PA5/PA6/PA7)
*/

#include "bsp_spi.h"
#include "bsp_board.h"

void bsp_spi_init(void)
{
    spi_parameter_struct spi_init_struct;

    rcu_periph_clock_enable(SPI_GPIO_RCU);
    rcu_periph_clock_enable(SPI_RCU);

    gpio_init(SPI_GPIO_PORT, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, SPI_SCK_PIN | SPI_MOSI_PIN);
    gpio_init(SPI_GPIO_PORT, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, SPI_MISO_PIN);

    spi_i2s_deinit(SPI_PERIPH);
    spi_struct_para_init(&spi_init_struct);
    spi_init_struct.trans_mode           = SPI_TRANSMODE_FULLDUPLEX;
    spi_init_struct.device_mode          = SPI_MASTER;
    spi_init_struct.frame_size           = SPI_FRAMESIZE_8BIT;
    spi_init_struct.clock_polarity_phase = SPI_CK_PL_LOW_PH_1EDGE;
    spi_init_struct.nss                  = SPI_NSS_SOFT;
    spi_init_struct.prescale             = SPI_PSC_8;
    spi_init_struct.endian               = SPI_ENDIAN_MSB;
    spi_init(SPI_PERIPH, &spi_init_struct);

    spi_enable(SPI_PERIPH);
}

uint8_t bsp_spi_transfer_byte(uint8_t data)
{
    while(RESET == spi_i2s_flag_get(SPI_PERIPH, SPI_FLAG_TBE)) {
    }
    spi_i2s_data_transmit(SPI_PERIPH, data);

    while(RESET == spi_i2s_flag_get(SPI_PERIPH, SPI_FLAG_RBNE)) {
    }
    return (uint8_t)spi_i2s_data_receive(SPI_PERIPH);
}
