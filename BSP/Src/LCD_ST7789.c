// #include "LCD_ST7789.h"
// #include "spi.h"
// #include "gpio.h"
// #include "main.h"

// //使用的控制芯片为ST7789V，分辨率为240*320，接口为SPI2，使用的引脚前缀为LCD_
// /*
// #define LCD_RST_Pin GPIO_PIN_3
// #define LCD_RST_GPIO_Port GPIOA

// #define LCD_NSS_Pin GPIO_PIN_12
// #define LCD_NSS_GPIO_Port GPIOB
// #define LCD_SCK_Pin GPIO_PIN_13
// #define LCD_SCK_GPIO_Port GPIOB
// #define LCD_MISO_Pin GPIO_PIN_14
// #define LCD_MISO_GPIO_Port GPIOB
// #define LCD_MOSI_Pin GPIO_PIN_15
// #define LCD_MOSI_GPIO_Port GPIOB
// #define LCD_RS_Pin GPIO_PIN_6
// #define LCD_RS_GPIO_Port GPIOC

// #define LCD_BL_Pin GPIO_PIN_5
// #define LCD_BL_GPIO_Port GPIOB


// */


// /*
// 参考代码：
// WriteComm(0x11);     

// Delay(120);                //ms            

// WriteComm(0x36);     
// WriteData(0x00);   

// WriteComm(0x3A);     
// WriteData(0x05);   

// WriteComm(0xB2);     
// WriteData(0x0C);   
// WriteData(0x0C);   
// WriteData(0x00);   
// WriteData(0x33);   
// WriteData(0x33);   

// WriteComm(0xB7);     
// WriteData(0x56);   

// WriteComm(0xBB);     
// WriteData(0x20);   

// WriteComm(0xC0);     
// WriteData(0x2C);   

// WriteComm(0xC2);     
// WriteData(0x01);   

// WriteComm(0xC3);     
// WriteData(0x0F);   

// WriteComm(0xC4);     
// WriteData(0x20);   

// WriteComm(0xC6);     
// WriteData(0x0F);   

// WriteComm(0xD0);     
// WriteData(0xA4);   
// WriteData(0xA1);   

// WriteComm(0xD6);     
// WriteData(0xA1);   

// WriteComm(0xE0);
// WriteData(0xF0);
// WriteData(0x00);
// WriteData(0x06);
// WriteData(0x06);
// WriteData(0x07);
// WriteData(0x05);
// WriteData(0x30);
// WriteData(0x44);
// WriteData(0x48);
// WriteData(0x38);
// WriteData(0x11);
// WriteData(0x10);
// WriteData(0x2E);
// WriteData(0x34);

// WriteComm(0xE1);
// WriteData(0xF0);
// WriteData(0x0A);
// WriteData(0x0E);
// WriteData(0x0D);
// WriteData(0x0B);
// WriteData(0x27);
// WriteData(0x2F);
// WriteData(0x44);
// WriteData(0x47);
// WriteData(0x35);
// WriteData(0x12);
// WriteData(0x12);
// WriteData(0x2C);
// WriteData(0x32);

// WriteComm(0x35);     
// WriteData(0x00);   

// WriteComm(0x21);     

// WriteComm(0x29);   
  

// WriteComm(0x2A);     //Column Address Set
// WriteData(0x00);   
// WriteData(0x00);   //0
// WriteData(0x01);   
// WriteData(0x3F);   

// WriteComm(0x2B);     //Row Address Set
// WriteData(0x00);   
// WriteData(0x00);   //0
// WriteData(0x00);   
// WriteData(0xEF);   

// WriteComm(0x2C);     

// */

// void LCD_SendCommand(uint8_t cmd)
// {
//     HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_RESET); // DC引脚拉低，表示发送命令
//     HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_RESET); // CS引脚拉低，选中LCD
//     HAL_SPI_Transmit(&hspi2, &cmd, 1, 100); // 通过SPI发送命令
//     HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_SET); // CS引脚拉高，取消选中LCD
// }

// void LCD_SendData(uint8_t data)
// {
//     HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_SET); // DC引脚拉高，表示发送数据
//     HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_RESET); // CS引脚拉低，选中LCD
//     HAL_SPI_Transmit(&hspi2, &data, 1, 100); // 通过SPI发送数据
//     HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_SET); // CS引脚拉高，取消选中LCD
// }

// void LCD_Reset(void)
// {
//     HAL_GPIO_WritePin(LCD_RST_GPIO_Port, LCD_RST_Pin, GPIO_PIN_RESET); // RST引脚拉低，复位LCD
//     HAL_Delay(20); //等待20ms
//     HAL_GPIO_WritePin(LCD_RST_GPIO_Port, LCD_RST_Pin, GPIO_PIN_SET); // RST引脚拉高，结束复位
//     HAL_Delay(120); //等待120ms，确保LCD完成复位
// }


// void LCD_Init(void)
// {
//     // //初始化GPIO引脚
//     // LCD_GPIO_Init( );

//     // //初始化SPI接口
//     // LCD_SPI_Init( );

//     //复位LCD
//     LCD_Reset( );

//     //发送初始化命令序列
//     LCD_SendCommand(0x11); // Sleep Out
//     HAL_Delay(120); // 等待120ms   
//     LCD_SendCommand(0x36); // Memory Data Access Control
//     LCD_SendData(0x00); // 参数设置
//     LCD_SendCommand(0x3A); // Interface Pixel Format
//     LCD_SendData(0x05); // 16-bit/pixel
//     LCD_SendCommand(0xB2); // Porch Setting
//     LCD_SendData(0x0C);
//     LCD_SendData(0x0C);
//     LCD_SendData(0x00);
//     LCD_SendData(0x33);
//     LCD_SendData(0x33);
//     LCD_SendCommand(0xB7); // Gate Control
//     LCD_SendData(0x56);
//     LCD_SendCommand(0xBB); // VCOM Setting
//     LCD_SendData(0x20);
//     LCD_SendCommand(0xC0); // LCM Control
//     LCD_SendData(0x2C);
//     LCD_SendCommand(0xC2); // VDV and VRH Command Enable
//     LCD_SendData(0x01);
//     LCD_SendCommand(0xC3); // VRH Set
//     LCD_SendData(0x0F);
//     LCD_SendCommand(0xC4); // VDV Set
//     LCD_SendData(0x20);
//     LCD_SendCommand(0xC6); // Frame Rate Control in Normal Mode
//     LCD_SendData(0x0F);
//     LCD_SendCommand(0xD0); // Power Control 1
//     LCD_SendData(0xA4);
//     LCD_SendData(0xA1);
//     LCD_SendCommand(0xD6); // Power Control 2
//     LCD_SendData(0xA1);
//     LCD_SendCommand(0xE0); // Positive Voltage Gamma Control
//     LCD_SendData(0xF0);
//     LCD_SendData(0x00);
//     LCD_SendData(0x06);
//     LCD_SendData(0x06);
//     LCD_SendData(0x07);
//     LCD_SendData(0x05);
//     LCD_SendData(0x30);
//     LCD_SendData(0x44);
//     LCD_SendData(0x48);
//     LCD_SendData(0x38);
//     LCD_SendData(0x11);    
//     LCD_SendData(0x10);
//     LCD_SendData(0x2E);
//     LCD_SendData(0x34);
//     LCD_SendCommand(0xE1); // Negative Voltage Gamma Control
//     LCD_SendData(0xF0);
//     LCD_SendData(0x0A);
//     LCD_SendData(0x0E);
//     LCD_SendData(0x0D);
//     LCD_SendData(0x0B);
//     LCD_SendData(0x27);
//     LCD_SendData(0x2F);
//     LCD_SendData(0x44);
//     LCD_SendData(0x47);
//     LCD_SendData(0x35);
//     LCD_SendData(0x12);
//     LCD_SendData(0x12);
//     LCD_SendData(0x2C);
//     LCD_SendData(0x32);
//     LCD_SendCommand(0x35); // Tearing Effect Line ON
//     LCD_SendData(0x00);
//     LCD_SendCommand(0x21); // Display Inversion ON
//     LCD_SendCommand(0x29); // Display ON
    
// }

// void LCD_Clear(uint16_t color)
// {
//     //设置列地址
//     LCD_SendCommand(0x2A);
//     LCD_SendData(0x00);
//     LCD_SendData(0x00); //起始列地址高8位
//     LCD_SendData(0x01);
//     LCD_SendData(0x3F); //结束列地址低8位（319）

//     //设置行地址
//     LCD_SendCommand(0x2B);
//     LCD_SendData(0x00);
//     LCD_SendData(0x00); //起始行地址高8位
//     LCD_SendData(0x00);
//     LCD_SendData(0xEF); //结束行地址低8位（239）

//     //写入像素数据
//     LCD_SendCommand(0x2C);
//     for (uint32_t i = 0; i < 240 * 320; i++) {
//         LCD_SendData(color >> 8); //发送颜色的高8位
//         LCD_SendData(color & 0xFF); //发送颜色的低8位
//     }
// }

// void LCD_DrawPixel(uint16_t x, uint16_t y, uint16_t color)
// {
//     //设置列地址
//     LCD_SendCommand(0x2A);
//     LCD_SendData(x >> 8); //起始列地址高8位
//     LCD_SendData(x & 0xFF); //起始列地址低8位
//     LCD_SendData(x >> 8); //结束列地址高8位（同起始地址）
//     LCD_SendData(x & 0xFF); //结束列地址低8位（同起始地址）

//     //设置行地址
//     LCD_SendCommand(0x2B);
//     LCD_SendData(y >> 8); //起始行地址高8位
//     LCD_SendData(y & 0xFF); //起始行地址低8位
//     LCD_SendData(y >> 8); //结束行地址高8位（同起始地址）
//     LCD_SendData(y & 0xFF); //结束行地址低8位（同起始地址）

//     //写入像素数据
//     LCD_SendCommand(0x2C);
//     LCD_SendData(color >> 8); //发送颜色的高8位
//     LCD_SendData(color & 0xFF); //发送颜色的低8位
// }


#include "LCD_ST7789.h"
#include "stm32f4xx_hal.h"
#include "main.h"

// 外部引用CubeMX生成的SPI和定时器句柄，名字不对就改这里
extern SPI_HandleTypeDef hspi2;
extern TIM_HandleTypeDef htim3;
extern DMA_HandleTypeDef hdma_spi2_tx;

uint8_t dma_tx_busy = 0;
/************************ 底层SPI发送 ************************/
// 发送命令
static void LCD_SendCmd(uint8_t cmd)
{
    HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi2, &cmd, 1, 100);
    HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_SET);
}

// 发送单字节数据
static void LCD_SendData(uint8_t data)
{
    HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi2, &data, 1, 100);
    HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_SET);
}

/************************ 基础功能函数 ************************/
// 硬件复位
void LCD_Reset(void)
{
    HAL_GPIO_WritePin(LCD_RST_GPIO_Port, LCD_RST_Pin, GPIO_PIN_RESET);
    HAL_Delay(20);
    HAL_GPIO_WritePin(LCD_RST_GPIO_Port, LCD_RST_Pin, GPIO_PIN_SET);
    HAL_Delay(120);
}

// 设置显示窗口（所有绘图的基础）
void LCD_SetWindow(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
    LCD_SendCmd(0x2A);   // 设置列地址
    LCD_SendData(x1 >> 8);
    LCD_SendData(x1 & 0xFF);
    LCD_SendData(x2 >> 8);
    LCD_SendData(x2 & 0xFF);

    LCD_SendCmd(0x2B);   // 设置行地址
    LCD_SendData(y1 >> 8);
    LCD_SendData(y1 & 0xFF);
    LCD_SendData(y2 >> 8);
    LCD_SendData(y2 & 0xFF);

    LCD_SendCmd(0x2C);   // 开始写显存
}

// 全屏清屏
void LCD_Clear(uint16_t color)
{
    uint8_t color_buf[2] = {color >> 8, color & 0xFF};
    LCD_SetWindow(0, 0, LCD_WIDTH-1, LCD_HEIGHT-1);

    // CS只拉一次，连续发数据，速度更快
    HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_RESET);
    for(uint32_t i = 0; i < LCD_WIDTH * LCD_HEIGHT; i++)
    {
        HAL_SPI_Transmit(&hspi2, color_buf, 2, 10);
    }
    HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_SET);
}

// 画单个像素点
void LCD_DrawPixel(uint16_t x, uint16_t y, uint16_t color)
{
    // 边界保护，防止越界
    if(x >= LCD_WIDTH || y >= LCD_HEIGHT) return;

    LCD_SetWindow(x, y, x, y);
    LCD_SendData(color >> 8);
    LCD_SendData(color & 0xFF);
}

/*
快速填充多个像素
*/
void LCD_DrawPixels(uint16_t x, uint16_t y, uint16_t w, uint16_t h, const uint16_t *colors)
{
    LCD_SetWindow(x, y, x + w - 1, y + h - 1);
    HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_RESET);
    
    uint32_t total = w * h;
    for(uint32_t i = 0; i < total; i++)
    {
        uint16_t color = colors[i];
        uint8_t high = color >> 8;
        uint8_t low  = color & 0xFF;
        HAL_SPI_Transmit(&hspi2, &high, 1, 10);
        HAL_SPI_Transmit(&hspi2, &low, 1, 10);
    }
    HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_SET);
}

/*
使用DMA快速填充多个像素
*/
void LCD_DrawPixels_DMA(uint16_t x, uint16_t y, uint16_t w, uint16_t h, const uint16_t *colors)
{
    if(dma_tx_busy) return; // DMA忙，丢弃本次刷新
    dma_tx_busy = 1;

    LCD_SetWindow(x, y, x + w - 1, y + h - 1);
    HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_RESET);
    
    uint32_t total = w * h * 2;
    HAL_SPI_Transmit_DMA(&hspi2, (uint8_t *)colors, (uint16_t)total);
}








void LCD_ShowImage(uint16_t x, uint16_t y, uint16_t w, uint16_t h, const uint16_t *img)
{
    LCD_SetWindow(x, y, x + w - 1, y + h - 1);
    HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_RESET);
    
    uint32_t total = w * h;
    for(uint32_t i = 0; i < total; i++)
    {
        uint16_t color = img[i];
        uint8_t high = color >> 8;
        uint8_t low  = color & 0xFF;
        HAL_SPI_Transmit(&hspi2, &high, 1, 10);
        HAL_SPI_Transmit(&hspi2, &low, 1, 10);
    }
    HAL_GPIO_WritePin(LCD_NSS_GPIO_Port, LCD_NSS_Pin, GPIO_PIN_SET);
}



// 背光亮度控制（0最暗，249最亮，和之前PWM配置对应）
void LCD_SetBacklight(uint16_t brightness)
{
    if(brightness > 249) brightness = 249;
    // 通道2，如果你用的其他通道就改TIM_CHANNEL_x
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, brightness);
}

/************************ 屏幕初始化 ************************/
void LCD_Init(void)
{
    LCD_Reset();  // 先硬件复位

    // 退出休眠
    LCD_SendCmd(0x11);
    HAL_Delay(120);

    // 内存访问控制（显示方向、RGB顺序）
    // 0x00=默认竖屏 | 0x60/0x70=横屏 | 0xC0=上下颠倒 | 0x08=BGR模式（红蓝反转时加这个）
    LCD_SendCmd(0x36);
    LCD_SendData(0xC0);

    // 像素格式：16位RGB565
    LCD_SendCmd(0x3A);
    LCD_SendData(0x05);

    //  porch设置
    LCD_SendCmd(0xB2);
    LCD_SendData(0x0C);
    LCD_SendData(0x0C);
    LCD_SendData(0x00);
    LCD_SendData(0x33);
    LCD_SendData(0x33);

    // 门控
    LCD_SendCmd(0xB7);
    LCD_SendData(0x56);

    // VCOM电压
    LCD_SendCmd(0xBB);
    LCD_SendData(0x20);

    // LCM控制
    LCD_SendCmd(0xC0);
    LCD_SendData(0x2C);

    LCD_SendCmd(0xC2);
    LCD_SendData(0x01);

    LCD_SendCmd(0xC3);
    LCD_SendData(0x0F);

    LCD_SendCmd(0xC4);
    LCD_SendData(0x20);

    // 正常模式帧率
    LCD_SendCmd(0xC6);
    LCD_SendData(0x0F);

    // 电源控制1
    LCD_SendCmd(0xD0);
    LCD_SendData(0xA4);
    LCD_SendData(0xA1);

    // 正电压伽马校准
    LCD_SendCmd(0xE0);
    uint8_t gamma_p[] = {0xF0,0x00,0x06,0x06,0x07,0x05,0x30,0x44,0x48,0x38,0x11,0x10,0x2E,0x34};
    for(uint8_t i = 0; i < 14; i++) LCD_SendData(gamma_p[i]);

    // 负电压伽马校准
    LCD_SendCmd(0xE1);
    uint8_t gamma_n[] = {0xF0,0x0A,0x0E,0x0D,0x0B,0x27,0x2F,0x44,0x47,0x35,0x12,0x12,0x2C,0x32};
    for(uint8_t i = 0; i < 14; i++) LCD_SendData(gamma_n[i]);

    // 显示反转（不需要可以删掉这行）
    LCD_SendCmd(0x21);
    // 开启显示
    LCD_SendCmd(0x29);
}


