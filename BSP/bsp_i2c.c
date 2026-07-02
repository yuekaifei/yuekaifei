/*!
    \file    bsp_i2c.c
    \brief   I2C0 驱动实现 (PB6/PB7)
*/

#include "bsp_i2c.h"
#include "bsp_board.h"

#define I2C_TIMEOUT_COUNT   100000U

static uint8_t i2c_wait_flag(uint32_t flag, FlagStatus status)
{
    uint32_t timeout = I2C_TIMEOUT_COUNT;

    while(i2c_flag_get(I2C_PERIPH, flag) == status) {
        if(--timeout == 0U) {
            return 0U;
        }
    }
    return 1U;
}

void bsp_i2c_init(void)
{
    rcu_periph_clock_enable(I2C_GPIO_RCU);
    rcu_periph_clock_enable(I2C_RCU);

    gpio_init(I2C_GPIO_PORT, GPIO_MODE_AF_OD, GPIO_OSPEED_50MHZ, I2C_SCL_PIN | I2C_SDA_PIN);

    i2c_deinit(I2C_PERIPH);
    i2c_clock_config(I2C_PERIPH, I2C_SPEED, I2C_DTCY_2);
    i2c_mode_addr_config(I2C_PERIPH, I2C_I2CMODE_ENABLE, I2C_ADDFORMAT_7BITS, 0x00U);
    i2c_enable(I2C_PERIPH);
    i2c_ack_config(I2C_PERIPH, I2C_ACK_ENABLE);
}

static uint8_t i2c_start_write_addr(uint8_t dev_addr)
{
    i2c_start_on_bus(I2C_PERIPH);
    if(!i2c_wait_flag(I2C_FLAG_SBSEND, RESET)) {
        return 0U;
    }

    i2c_master_addressing(I2C_PERIPH, dev_addr, I2C_TRANSMITTER);
    if(!i2c_wait_flag(I2C_FLAG_ADDSEND, RESET)) {
        return 0U;
    }
    i2c_flag_clear(I2C_PERIPH, I2C_FLAG_ADDSEND);
    return 1U;
}

static uint8_t i2c_send_byte(uint8_t data)
{
    i2c_data_transmit(I2C_PERIPH, data);
    if(!i2c_wait_flag(I2C_FLAG_BTC, RESET)) {
        return 0U;
    }
    return 1U;
}

uint8_t bsp_i2c_write(uint8_t dev_addr, uint8_t reg_addr, const uint8_t *data, uint16_t len)
{
    uint16_t i;

    if(!i2c_start_write_addr(dev_addr)) {
        i2c_stop_on_bus(I2C_PERIPH);
        return 0U;
    }
    if(!i2c_send_byte(reg_addr)) {
        i2c_stop_on_bus(I2C_PERIPH);
        return 0U;
    }

    for(i = 0U; i < len; i++) {
        if(!i2c_send_byte(data[i])) {
            i2c_stop_on_bus(I2C_PERIPH);
            return 0U;
        }
    }

    i2c_stop_on_bus(I2C_PERIPH);
    return 1U;
}

uint8_t bsp_i2c_read(uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t len)
{
    uint16_t i;

    if(!i2c_start_write_addr(dev_addr)) {
        i2c_stop_on_bus(I2C_PERIPH);
        return 0U;
    }
    if(!i2c_send_byte(reg_addr)) {
        i2c_stop_on_bus(I2C_PERIPH);
        return 0U;
    }

    i2c_start_on_bus(I2C_PERIPH);
    if(!i2c_wait_flag(I2C_FLAG_SBSEND, RESET)) {
        return 0U;
    }

    i2c_master_addressing(I2C_PERIPH, dev_addr | 0x01U, I2C_RECEIVER);
    if(!i2c_wait_flag(I2C_FLAG_ADDSEND, RESET)) {
        return 0U;
    }
    i2c_flag_clear(I2C_PERIPH, I2C_FLAG_ADDSEND);

    if(len == 1U) {
        i2c_ack_config(I2C_PERIPH, I2C_ACK_DISABLE);
        i2c_stop_on_bus(I2C_PERIPH);
        if(!i2c_wait_flag(I2C_FLAG_RBNE, RESET)) {
            i2c_ack_config(I2C_PERIPH, I2C_ACK_ENABLE);
            return 0U;
        }
        data[0] = i2c_data_receive(I2C_PERIPH);
        i2c_ack_config(I2C_PERIPH, I2C_ACK_ENABLE);
        return 1U;
    }

    for(i = 0U; i < len; i++) {
        if(i == (len - 1U)) {
            i2c_ack_config(I2C_PERIPH, I2C_ACK_DISABLE);
            i2c_stop_on_bus(I2C_PERIPH);
        }
        if(!i2c_wait_flag(I2C_FLAG_RBNE, RESET)) {
            i2c_ack_config(I2C_PERIPH, I2C_ACK_ENABLE);
            return 0U;
        }
        data[i] = i2c_data_receive(I2C_PERIPH);
    }

    i2c_ack_config(I2C_PERIPH, I2C_ACK_ENABLE);
    return 1U;
}
