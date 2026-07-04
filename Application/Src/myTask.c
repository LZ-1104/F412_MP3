#include "myTask.h"

#include "FreeRTOS.h"
#include "task.h"

#include "stm32f4xx_hal.h"

#include "log.h"
#include "lvgl.h"
#include "lv_port_disp.h"

TaskHandle_t LEDR_Task_Handle = NULL;
TaskHandle_t LEDG_Task_Handle = NULL;
TaskHandle_t LEDB_Task_Handle = NULL;
TaskHandle_t LVGL_Task_Handle = NULL;
TaskHandle_t Print_Task_Handle = NULL;


void LEDR_Task(void* argument);
void LEDG_Task(void* argument);
void LEDB_Task(void* argument);

void LVGL_Task(void* argument);
void PrintTask(void* argument);



void vApplicationTickHook( void )
{
  lv_tick_inc(1); // 每个tick增加1毫秒
   /* This function will be called by each tick interrupt if
   configUSE_TICK_HOOK is set to 1 in FreeRTOSConfig.h. User code can be
   added here, but the tick hook is called from an interrupt context, so
   code must not attempt to block, and only the interrupt safe FreeRTOS API
   functions can be used (those that end in FromISR()). */
}

void vApplicationIdleHook( void )
{
    vTaskDelay(1); // 在空闲任务中添加一个小的延时，避免CPU占用过高
   /* This function will be called on each cycle of the idle task.  In this
   case, it does nothing useful.  It could be used to put the CPU into a low
   power state, and should not block. */
}

void AppTaskCreate(void* argument)
{
    BaseType_t xReturned = pdPASS;
    //进入临界区
    taskENTER_CRITICAL();
    //创建应用任务
    xReturned = xTaskCreate(LEDR_Task, "LEDR_Task", 128, NULL, 1, &LEDR_Task_Handle);
    if (xReturned == pdPASS) {
        // 任务创建成功，继续创建其他任务
        log_Debug("LEDR_Task created successfully.");
    }
    xReturned = xTaskCreate(LEDG_Task, "LEDG_Task", 128, NULL, 1, &LEDG_Task_Handle);
    if (xReturned == pdPASS) {
        log_Debug("LEDG_Task created successfully.");
    }
    xReturned = xTaskCreate(LEDB_Task, "LEDB_Task", 128, NULL, 1, &LEDB_Task_Handle);
    if (xReturned == pdPASS) {
        log_Debug("LEDB_Task created successfully.");
    }
    xReturned = xTaskCreate(LVGL_Task, "LVGL_Task", 1024, NULL, 1, &LVGL_Task_Handle);
    if (xReturned == pdPASS) {
        log_Debug("LVGL_Task created successfully.");
    }
    xReturned = xTaskCreate(PrintTask, "Print_Task", 512, NULL, 1, &Print_Task_Handle);
    if (xReturned == pdPASS) {
        log_Debug("Print_Task created successfully.");
    }
    vTaskDelete(NULL); // 删除创建任务的临时任务
    taskEXIT_CRITICAL();
}


//LVGL相关的任务函数示例，实际应用中可以根据需要调整
void LVGL_Task(void* argument)
{
    (void)argument;
    // 初始化LVGL
    lv_init();
    lv_port_disp_init();

    // 创建LVGL界面，例如一个简单的标签，标签内容为蓝色的 "Hello, LVGL!"
    lv_obj_t * label = lv_label_create(lv_scr_act());
    lv_label_set_text(label, "Hello, LVGL!");
    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_text_color(label, lv_color_hex(0x0000FF), 0); // 设置文本颜色为蓝色


    while(1) {
        lv_timer_handler(); // 处理LVGL任务
        vTaskDelay(pdMS_TO_TICKS(10)); // 延时，避免占用过多CPU资源
    }
}

//任务占用打印任务
void PrintTask(void* argument)
{
    uint8_t buffer[256];
    while(1) {
        vTaskList(buffer); // 获取当前任务列表
        log_Info("""\n任务名称\t\t状态\t优先级\t堆栈\t编号\n%s", buffer); // 打印任务列表
        vTaskDelay(pdMS_TO_TICKS(10000)); // 每隔10秒打印一次
    }
}
























void LEDR_Task(void* argument)
{
    //初始化LEDR引脚PB5
    __HAL_RCC_GPIOB_CLK_ENABLE();
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_5;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    while(1) {
        HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_5);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void LEDG_Task(void* argument)
{
    //初始化LEDG引脚PB0
    __HAL_RCC_GPIOB_CLK_ENABLE();
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_0;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    while(1) {
        HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void LEDB_Task(void* argument)
{
    //初始化LEDB引脚PB1
    __HAL_RCC_GPIOB_CLK_ENABLE();
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_1;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    while(1) {
        HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_1);
        vTaskDelay(pdMS_TO_TICKS(1500));
    }
}