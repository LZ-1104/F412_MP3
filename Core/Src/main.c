/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "crc.h"
#include "dma.h"
#include "fatfs.h"
#include "i2c.h"
#include "rng.h"
#include "rtc.h"
#include "sdio.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include "LCD_ST7789.h"
#include "LCD_Data.h"
#include "lvgl.h"
#include "lv_port_disp.h"
#include "lv_port_indev.h"
// #include "UI.h"
#include "log.h"
#include "myui.h"
#include "string.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
extern const uint16_t da_rgb565[];
extern DMA_HandleTypeDef hdma_spi2_tx;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
// static lv_obj_t *g_touch_status = NULL;

// static void touch_btn_event_cb(lv_event_t *e)
// {
//     lv_event_code_t code = lv_event_get_code(e);
//     lv_obj_t *btn = lv_event_get_target(e);

//     if(code == LV_EVENT_PRESSED) {
//         lv_obj_set_style_bg_color(btn, lv_color_hex(0x44AA44), 0);
//         if(g_touch_status) lv_label_set_text(g_touch_status, "Status: PRESSED");
//         log_Info("Touch button pressed");
//     }
//     else if(code == LV_EVENT_RELEASED) {
//         lv_obj_set_style_bg_color(btn, lv_color_hex(0x2E6BD1), 0);
//         if(g_touch_status) lv_label_set_text(g_touch_status, "Status: RELEASED");
//         log_Info("Touch button released");
//     }
//     else if(code == LV_EVENT_CLICKED) {
//         if(g_touch_status) lv_label_set_text(g_touch_status, "Status: CLICKED");
//         log_Info("Touch button clicked");
//     }
// }

/*
测试LVGL控制触摸屏
*/
void LV_TEST(void)
{
    lv_init();
    lv_port_disp_init();
    lv_port_indev_init();

    lv_obj_set_style_bg_color(lv_screen_active(), lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_bg_opa(lv_screen_active(), LV_OPA_COVER, 0);

    // 创建一个标签对象
    lv_obj_t * label = lv_label_create(lv_scr_act());
    lv_label_set_text(label, "你好, 世界!");
    lv_obj_set_style_text_font(label, &YaHei_Consolas_Hybrid_1_12, 0);
    lv_obj_set_style_text_color(label, lv_color_hex(0x000000), 0);
    lv_obj_align(label, LV_ALIGN_CENTER, 0, -80);//中间偏上显示

    // //LVGL触摸测试
    // lv_obj_t * touch_label = lv_label_create(lv_scr_act());
    // lv_label_set_text(touch_label, "Touch me!");
    // lv_obj_set_style_text_color(touch_label, lv_color_hex(0x000000), 0);
    // lv_obj_align(touch_label, LV_ALIGN_CENTER, 0, -40);

    // lv_obj_t *btn = lv_button_create(lv_scr_act());
    // lv_obj_set_size(btn, 140, 50);
    // lv_obj_set_style_bg_color(btn, lv_color_hex(0x2E6BD1), 0);
    // lv_obj_align(btn, LV_ALIGN_CENTER, 0, 0);
    // lv_obj_add_event_cb(btn, touch_btn_event_cb, LV_EVENT_ALL, NULL);

    // lv_obj_t *btn_label = lv_label_create(btn);
    // lv_label_set_text(btn_label, "Tap Here");
    // lv_obj_center(btn_label);

    // g_touch_status = lv_label_create(lv_scr_act());
    // lv_label_set_text(g_touch_status, "Status: WAIT");
    // lv_obj_set_style_text_color(g_touch_status, lv_color_hex(0x000000), 0);
    // lv_obj_align(g_touch_status, LV_ALIGN_BOTTOM_MID, 0, -40);
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_ADC1_Init();
  MX_CRC_Init();
  MX_I2C1_Init();
  MX_RNG_Init();
  MX_SDIO_SD_Init();
  MX_SPI1_Init();
  MX_SPI2_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_USART1_UART_Init();
  MX_FATFS_Init();
  MX_RTC_Init();
  /* USER CODE BEGIN 2 */
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
  __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 200); // Set duty cycle to 50%

  log_Init(); // 初始化日志系统
  log_Info("System initialized successfully.");
  HAL_Delay(1000); // 等待外设稳定
  LCD_Init( );
  // LCD_Clear(0xF800);
  // LCD_DrawPixels_DMA(120, 160, 1, 1, (uint16_t[]){LCD_COLOR_RED}); // 在屏幕中心绘制一个红色像素

  FATFS fs;
  FIL file;
  FRESULT res;

  // 挂载文件系统
  res = f_mount(&fs, "F:", 1);
  if (res != FR_OK) {
    log_Error("FATFS 挂载失败: %d", res);
  }
  HAL_Delay(100); // 确保SD卡初始化完成
  // 创建并写入文件
  res = f_open(&file, "F:test.txt", FA_CREATE_ALWAYS | FA_WRITE);
  if (res != FR_OK) {
    log_Error("FATFS 打开文件失败: %d", res);
  }
  HAL_Delay(100); // 确保文件系统初始化完成
  const char* text = "Hello, FATFS!";
  UINT bytesWritten;
  res = f_write(&file, text, strlen(text), &bytesWritten);
  if (res != FR_OK || bytesWritten != strlen(text)) {
    log_Error("FATFS 写入文件失败: %d", res);
    f_close(&file);
  }
  else {
    log_Debug("FATFS 文件写入成功");
  }
  f_close(&file);

  HAL_Delay(100); // 确保文件系统稳定
  //读取文件
  res = f_open(&file, "F:test.txt", FA_READ);
  if (res != FR_OK) {
    log_Error("FATFS 打开文件失败: %d", res);
  }
  else {
    char buffer[64];
    UINT bytesRead;
    res = f_read(&file, buffer, sizeof(buffer) - 1, &bytesRead);
    if (res != FR_OK) {
      log_Error("FATFS 读取文件失败: %d", res);
    }
    else {
      buffer[bytesRead] = '\0'; // Null-terminate the string
      log_Debug("FATFS 文件内容: %s", buffer);
    }
    f_close(&file);
  }

  LCD_ShowImage(0, 0, LCD_WIDTH, LCD_HEIGHT, da_rgb565);
  HAL_Delay(500);
  LCD_Clear(LCD_COLOR_BLUE); // 全屏清白
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  LV_TEST(); // 初始化

  //HOME_Page_Create(); // 创建主页界面
  // lv_phone_ui_init(); // 创建手机UI界面
  while (1)
  {
    // HAL_UART_Transmit(&huart1, (uint8_t*)"Hello, World!\r\n", 15, HAL_MAX_DELAY);
    // HAL_Delay(1000);
    // for(uint16_t x = 0; x < LCD_WIDTH; x++)
    // {
    //   for(uint16_t y = 0; y < LCD_HEIGHT; y++)
    //   {
    //     LCD_DrawPixel(x, y, LCD_COLOR_GREEN); // 在屏幕中间绘制一条绿色水平线
    //   }
    // }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    lv_timer_handler(); // 处理LVGL任务
    HAL_Delay(5); // 小延时，避免占用过多CPU资源
     /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_LSI|RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.LSEState = RCC_LSE_OFF;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 6;
  RCC_OscInitStruct.PLL.PLLN = 100;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  RCC_OscInitStruct.PLL.PLLR = 2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }

  /** Enables the Clock Security System
  */
  HAL_RCC_EnableCSS();
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
