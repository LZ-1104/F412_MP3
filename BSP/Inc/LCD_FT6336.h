#ifndef _LCD_FT6336_H_
#define _LCD_FT6336_H_

#include <stdint.h>
#include <stdbool.h>

/************************* 硬件参数配置 *************************/
#define FT6336_I2C_ADDR        0x38    // 7位I2C设备地址（8位写:0x70 读:0x71）
#define FT6336_MAX_TOUCH_POINT 2       // 最大支持触摸点数

/************************* 寄存器地址定义 *************************/
// 系统控制寄存器
#define FT6336_REG_MODE_SWITCH     0x00    // 模式切换寄存器
#define FT6336_REG_TD_STATUS       0x02    // 触摸点数量状态
#define FT6336_REG_CHIP_ID_L       0xA0    // 芯片型号ID低字节
#define FT6336_REG_FIRMWARE_VER    0xA6    // 固件版本
#define FT6336_REG_VENDOR_ID       0xA8    // 厂商ID
#define FT6336_REG_PMODE           0xA5    // 功耗模式
#define FT6336_REG_STATE           0xBC    // 工作状态控制

// 触摸点1寄存器
#define FT6336_REG_P1_XH           0x03
#define FT6336_REG_P1_XL           0x04
#define FT6336_REG_P1_YH           0x05
#define FT6336_REG_P1_YL           0x06

// 触摸点2寄存器
#define FT6336_REG_P2_XH           0x09
#define FT6336_REG_P2_XL           0x0A
#define FT6336_REG_P2_YH           0x0B
#define FT6336_REG_P2_YL           0x0C

// 配置参数寄存器
#define FT6336_REG_TH_GROUP        0x80    // 触摸阈值
#define FT6336_REG_PERIOD_ACTIVE   0x88    // 活跃模式扫描周期
#define FT6336_REG_PERIOD_MONITOR  0x89    // 低功耗模式扫描周期

/************************* 事件与状态定义 *************************/
typedef enum {
    TOUCH_EVENT_DOWN     = 0x00,   // 按下
    TOUCH_EVENT_UP       = 0x01,   // 抬起
    TOUCH_EVENT_CONTACT  = 0x02,   // 接触/移动
    TOUCH_EVENT_NONE     = 0x03    // 无事件
} touch_event_t;

typedef enum {
    FT6336_MODE_ACTIVE   = 0x00,   // 正常工作模式
    FT6336_MODE_MONITOR  = 0x01,   // 低功耗监测模式
    FT6336_MODE_STANDBY  = 0x02,   // 待机模式
    FT6336_MODE_HIBERNATE= 0x03    // 休眠模式
} ft6336_power_mode_t;

/************************* 数据结构 *************************/
typedef struct {
    uint16_t x;          // X坐标（12位，0~4095）
    uint16_t y;          // Y坐标（12位，0~4095）
    uint8_t  id;         // 触点ID（0/1区分两个触摸点）
    touch_event_t event; // 触摸事件
    bool     valid;      // 该触点是否有效
} touch_point_t;

/************************* 公共函数声明 *************************/
/**
 * @brief  初始化FT6336触摸芯片
 * @return true:初始化成功 false:初始化失败（芯片未连接/ID不匹配）
 */
bool ft6336_init(void);

/**
 * @brief  读取所有触摸点数据
 * @param  points 输出触摸点数组，至少2个元素
 * @return uint8_t 当前有效触摸点数（0~2）
 */
uint8_t ft6336_read_touch_points(touch_point_t *points);

/**
 * @brief  设置触摸灵敏度阈值
 * @param  threshold 阈值值（0~255，值越小越灵敏）
 */
void ft6336_set_threshold(uint8_t threshold);

/**
 * @brief  设置芯片功耗模式
 * @param  mode 功耗模式枚举
 */
void ft6336_set_power_mode(ft6336_power_mode_t mode);

/**
 * @brief  软件复位芯片
 */
void ft6336_soft_reset(void);

/************************* 平台移植接口（必须实现） *************************/
/**
 * @brief  I2C连续写寄存器
 * @param  reg_addr 寄存器起始地址
 * @param  data     待写入数据缓冲区
 * @param  len      写入数据长度
 * @return true:成功 false:失败
 */
bool ft6336_i2c_write_reg(uint8_t reg_addr, const uint8_t *data, uint16_t len);

/**
 * @brief  I2C连续读寄存器
 * @param  reg_addr 寄存器起始地址
 * @param  data     接收数据缓冲区
 * @param  len      读取数据长度
 * @return true:成功 false:失败
 */
bool ft6336_i2c_read_reg(uint8_t reg_addr, uint8_t *data, uint16_t len);

/**
 * @brief  毫秒级延时函数
 * @param  ms 延时毫秒数
 */
void ft6336_delay_ms(uint32_t ms);

#endif // _LCD_FT6336_H_