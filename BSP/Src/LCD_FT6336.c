#include "LCD_FT6336.h"
#include "stm32f4xx_hal.h"
#include <string.h> // for memcpy
#include "i2c.h" // 包含I2C句柄定义

#include "log.h" // 包含日志函数定义
/************************* 内部宏定义 *************************/
#define CHIP_ID_FT6336G    0x01
#define CHIP_ID_FT6336U    0x02
#define VENDOR_ID_FOCAL    0x11

/************************* 私有函数声明 *************************/
static bool ft6336_check_chip_id(void);
static void ft6336_default_config(void);

/************************* 公共函数实现 *************************/
bool ft6336_init(void)
{
    // 1. 检测芯片是否存在
    if (!ft6336_check_chip_id()) {
        return false;
    }

    // 2. 加载默认配置
    ft6336_default_config();

    return true;
}

uint8_t ft6336_read_touch_points(touch_point_t *points)
{
    uint8_t reg_buf[13]; // 0x02 ~ 0x0E 共13个寄存器
    uint8_t touch_num = 0;

    // 一次性读取所有触摸状态寄存器
    if (!ft6336_i2c_read_reg(FT6336_REG_TD_STATUS, reg_buf, sizeof(reg_buf))) {
        log_Error("Read touch register fail");
        return 0;
    }

    // 获取有效触摸点数
    touch_num = reg_buf[0] & 0x0F;
    if (touch_num > FT6336_MAX_TOUCH_POINT) {
        touch_num = FT6336_MAX_TOUCH_POINT;
    }

    // 初始化所有触点为无效
    for (uint8_t i = 0; i < FT6336_MAX_TOUCH_POINT; i++) {
        points[i].valid = false;
    }

    // 解析第1个触摸点 12bit坐标 0~4095
    if (touch_num >= 1) {
        points[0].x     = (((uint16_t)reg_buf[1] & 0x0F) << 8) | reg_buf[2];
        points[0].y     = (((uint16_t)reg_buf[3] & 0x0F) << 8) | reg_buf[4];
        points[0].event = (touch_event_t)((reg_buf[1] >> 6) & 0x03);
        points[0].id    = (reg_buf[3] >> 4) & 0x0F;
        points[0].valid = true;
    }

    // 解析第2个触摸点 12bit坐标 0~4095
    if (touch_num >= 2) {
        points[1].x     = (((uint16_t)reg_buf[7] & 0x0F) << 8) | reg_buf[8];
        points[1].y     = (((uint16_t)reg_buf[9] & 0x0F) << 8) | reg_buf[10];
        points[1].event = (touch_event_t)((reg_buf[7] >> 6) & 0x03);
        points[1].id    = (reg_buf[9] >> 4) & 0x0F;
        points[1].valid = true;
    }

    return touch_num;
}

void ft6336_set_threshold(uint8_t threshold)
{
    ft6336_i2c_write_reg(FT6336_REG_TH_GROUP, &threshold, 1);
}

void ft6336_set_power_mode(ft6336_power_mode_t mode)
{
    uint8_t val = (uint8_t)mode;
    ft6336_i2c_write_reg(FT6336_REG_PMODE, &val, 1);
}

void ft6336_soft_reset(void)
{
    uint8_t val = 0x00;
    // 切换到普通模式实现软件复位
    ft6336_i2c_write_reg(FT6336_REG_MODE_SWITCH, &val, 1);
    ft6336_delay_ms(10);
}

/************************* 内部函数实现 *************************/
static bool ft6336_check_chip_id(void)
{
    uint8_t vendor_id = 0;
    uint8_t chip_id = 0;

    // 读取厂商ID
    ft6336_i2c_read_reg(FT6336_REG_VENDOR_ID, &vendor_id, 1);
    if (vendor_id != VENDOR_ID_FOCAL) {
        log_Error("Invalid vendor ID: 0x%02X", vendor_id);
        return false;
    }

    // 读取芯片型号ID
    ft6336_i2c_read_reg(FT6336_REG_CHIP_ID_L, &chip_id, 1);
    if (chip_id != CHIP_ID_FT6336G && chip_id != CHIP_ID_FT6336U) {
        log_Error("Invalid chip ID: 0x%02X", chip_id);
        return false;
    }

    log_Info("FT6336 chip ID verified successfully");
    return true;
}

static void ft6336_default_config(void)
{
    uint8_t val;

    // 1. 确保处于普通工作模式
    val = 0x00;
    ft6336_i2c_write_reg(FT6336_REG_MODE_SWITCH, &val, 1);
    ft6336_delay_ms(5);

    // 2. 设置触摸阈值（默认0xBB，值越小灵敏度越高）
    val = 0x55;
    ft6336_set_threshold(val);

    // 3. 设置活跃模式扫描周期（默认0x08，值越小报点率越高）
    val = 0x08;
    ft6336_i2c_write_reg(FT6336_REG_PERIOD_ACTIVE, &val, 1);

    // 4. 设置低功耗模式扫描周期
    val = 0x08;
    ft6336_i2c_write_reg(FT6336_REG_PERIOD_MONITOR, &val, 1);
}

// 修复栈溢出：缩小缓冲区，限制单次写入长度
bool ft6336_i2c_write_reg(uint8_t reg_addr, const uint8_t *data, uint16_t len)
{
    if(len > 15)
    {
        log_Error("Write length exceed limit");
        return false;
    }
    uint8_t buf[16];
    buf[0] = reg_addr;
    memcpy(&buf[1], data, len);
    
    return HAL_I2C_Master_Transmit(&hi2c1, FT6336_I2C_ADDR << 1, 
                                   buf, len + 1, 100) == HAL_OK;
}

bool ft6336_i2c_read_reg(uint8_t reg_addr, uint8_t *data, uint16_t len)
{
    // 先写寄存器地址，再读数据
    if (HAL_I2C_Master_Transmit(&hi2c1, FT6336_I2C_ADDR << 1, 
                                &reg_addr, 1, 100) != HAL_OK) {
        log_Error("Failed to transmit register address");
        return false;
    }
    return HAL_I2C_Master_Receive(&hi2c1, (FT6336_I2C_ADDR << 1) | 0x01, 
                                  data, len, 100) == HAL_OK;
}

void ft6336_delay_ms(uint32_t ms)
{
    HAL_Delay(ms);
}