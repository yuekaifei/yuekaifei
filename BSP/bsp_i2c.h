/*!
    \file    bsp_i2c.h
    \brief   I2C 驱动接口
*/

#ifndef BSP_I2C_H
#define BSP_I2C_H

#include <stdint.h>

void bsp_i2c_init(void);
uint8_t bsp_i2c_write(uint8_t dev_addr, uint8_t reg_addr, const uint8_t *data, uint16_t len);
uint8_t bsp_i2c_read(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t len);

#endif /* BSP_I2C_H */
