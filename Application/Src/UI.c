#include "lvgl.h"
// #include "lv_linux_drm.h"
// #include "lv_evdev.h"
#include "lv_port_disp.h"
#include "lv_port_indev.h"

#include "UI.h"
#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "time.h"

// #define DRM_DEVICE "/dev/dri/card0"         //< DRM 设备路径
// #define EVDEV_DEVICE "/dev/input/event0"    //< evdev 设备路径

/*
主要颜色定义
*/
#define COLOR_BLACK     (0x000000)  //<黑色
#define COLOR_GRAY      (0x808080)  //<灰色
#define COLOR_WHITE     (0xFFFFFF)  //<白色
#define COLOR_BLUE      (0x0000FF)  //<蓝色
#define COLOR_ORANGE    (0xFFA500)  //<橙色
#define COLOR_PURPLE    (0x800080)  //<紫色
#define COLOR_BROWN     (0xA52A2A)  //<棕色
#define COLOR_PINK      (0xFFC0CB)  //<粉色
#define COLOR_GREEN     (0x00FF00)  //<绿色
#define COLOR_RED       (0xFF0000)  //<红色
#define COLOR_YELLOW    (0xFFFF00)  //<黄色
#define COLOR_CYAN      (0x00FFFF)  //<青色
#define COLOR_MAGENTA   (0xFF00FF)  //<品红色




lv_display_t *disp;
lv_indev_t *indev;
lv_obj_t* time_label;

uint32_t total_sec = 0; // 用于记录总秒数，初始为0
static lv_timer_t *time_timer = NULL;
char time_buf[9];

// /// @brief 初始化 UI
// /// @param  
// void UI_Init(void)
// {
//     // 初始化 LVGL
//     lv_init();

//     // 初始化 DRM 显示驱动
//     disp = lv_linux_drm_create();
//     lv_linux_drm_set_file(disp, DRM_DEVICE, -1);
//     if (disp == NULL) {
//         fprintf(stderr, "Failed to initialize DRM display driver\n");
//         exit(-1);
//     }
//     // 初始化 evdev 输入驱动
//     indev = lv_evdev_create(LV_INDEV_TYPE_POINTER, EVDEV_DEVICE);
//     if (indev == NULL) {
//         fprintf(stderr, "Failed to initialize evdev input driver\n");
//         exit(-1);
//     }
// }


static void btn_home_event_cb(lv_event_t* e)
{
    // 这里可以添加点击主页按钮后的逻辑，例如切换到主页界面
    fprintf(stderr, "Home button clicked!\n");
    HOME_Page_Create();
}

static void btn_back_event_cb(lv_event_t* e)
{
    // 这里可以添加点击返回按钮后的逻辑，例如返回上一个界面
    fprintf(stderr, "Back button clicked!\n");
}

static void btn_multitask_event_cb(lv_event_t* e)
{
    // 这里可以添加点击多任务按钮后的逻辑，例如显示多任务界面
    fprintf(stderr, "Multitask button clicked!\n");
}



static void time_update_task_cb(lv_timer_t* timer)
{
    total_sec++;

    // 拆分出时、分、秒
    uint8_t hour = total_sec / 3600;
    uint8_t min  = (total_sec % 3600) / 60;
    uint8_t sec  = total_sec % 60;

    // %02d 自动补前导零，保证固定2位宽度
    lv_snprintf(time_buf, sizeof(time_buf), "%02d:%02d:%02d", hour, min, sec);
    lv_label_set_text(time_label, time_buf);

}


//状态栏创建
void STATUS_Bar_Create(void)
{
    //设置一个长条矩形作为父类，放置再整个屏幕的顶部，内置蓝牙和电池等图标
    lv_obj_t* header = lv_obj_create(lv_scr_act());//创建一个对象，父对象为当前活动屏幕
    lv_obj_set_size(header, lv_disp_get_hor_res(disp), 40);
    lv_obj_set_style_bg_color(header, lv_color_hex(COLOR_CYAN), 1);//< 设置背景颜色为半透明白色
    lv_obj_set_style_bg_opa(header, LV_OPA_TRANSP, 0);
    lv_obj_set_style_radius(header, 0, 0);
    lv_obj_set_style_border_width(header, 0, 0);
    lv_obj_set_style_pad_all(header, 0, 0);
    lv_obj_set_style_pad_row(header, 0, 0);
    lv_obj_set_style_pad_column(header, 0, 0);
    lv_obj_align(header, LV_ALIGN_TOP_MID, 0, 0);

    //在状态栏左侧显示当前时间，并实时更新
    time_label = lv_label_create(header);
    lv_label_set_text(time_label, time_buf);
    lv_obj_set_style_text_color(time_label, lv_color_hex(COLOR_BLACK), 0);
    lv_obj_set_style_text_font(time_label, &lv_font_montserrat_16, 0);
    lv_obj_align(time_label, LV_ALIGN_LEFT_MID, 10, 0);
    time_timer = lv_timer_create(time_update_task_cb, 1000, time_label);

    // 在标题栏的右侧添加蓝牙和电池图标
    lv_obj_t* bt_icon = lv_label_create(header);
    lv_label_set_text(bt_icon, LV_SYMBOL_BLUETOOTH);
    lv_obj_set_style_text_color(bt_icon, lv_color_hex(COLOR_BLUE), 0);//< 设置文本颜色为蓝色
    lv_obj_set_style_text_font(bt_icon, &lv_font_montserrat_16, 0);
    lv_obj_align(bt_icon, LV_ALIGN_RIGHT_MID, -50, 0);

    // 添加电池图标
    lv_obj_t* battery_icon = lv_label_create(header);
    lv_label_set_text(battery_icon, LV_SYMBOL_BATTERY_FULL);
    lv_obj_set_style_text_color(battery_icon, lv_color_hex(COLOR_GREEN), 0);//< 设置文本颜色为绿色
    lv_obj_set_style_text_font(battery_icon, &lv_font_montserrat_16, 0);
    lv_obj_align(battery_icon, LV_ALIGN_RIGHT_MID, -10, 0);
}



//导航栏创建
void NAV_Bar_Create(void)
{
    //在屏幕底部添加一个导航栏，内置三个图标，分别是主页建，返回键和多任务键
    lv_obj_t* nav_bar = lv_obj_create(lv_scr_act());
    lv_obj_set_size(nav_bar, lv_disp_get_hor_res(disp), 40);
    lv_obj_set_style_bg_color(nav_bar, lv_color_hex(COLOR_BLACK), 0);//< 设置背景颜色为半透明白色
    lv_obj_set_style_bg_opa(nav_bar, LV_OPA_TRANSP, 0);
    lv_obj_set_style_radius(nav_bar, 0, 0);
    lv_obj_set_style_border_width(nav_bar, 0, 0);
    lv_obj_set_style_pad_all(nav_bar, 0, 0);
    lv_obj_set_style_pad_row(nav_bar, 0, 0);
    lv_obj_set_style_pad_column(nav_bar, 0, 0);
    lv_obj_align(nav_bar, LV_ALIGN_BOTTOM_MID, 0, 0);

    //主页按钮
    lv_obj_t *home_btn = lv_btn_create(nav_bar);
    lv_obj_set_size(home_btn, 80, 40);
    lv_obj_set_style_bg_color(home_btn, lv_color_hex(COLOR_BLACK), 0);
    lv_obj_set_style_bg_opa(home_btn, LV_OPA_TRANSP, 0); //< 设置按钮背景为半透明白色
    lv_obj_set_style_border_width(home_btn, 0, 0);      //< 设置按钮无边框
    lv_obj_set_style_radius(home_btn, 0, 0);            //< 设置按钮无圆角
    lv_obj_align(home_btn, LV_ALIGN_CENTER, 0, 0);
    lv_obj_t *home_label = lv_label_create(home_btn);
    lv_obj_set_style_text_color(home_label, lv_color_hex(COLOR_BLACK), 0);
    lv_obj_set_style_text_font(home_label, &lv_font_montserrat_16, 0);
    lv_label_set_text(home_label, LV_SYMBOL_HOME);
    lv_obj_center(home_label);
    lv_obj_add_event_cb(home_btn, btn_home_event_cb, LV_EVENT_CLICKED, NULL);

    //返回按钮
    lv_obj_t *back_btn = lv_btn_create(nav_bar);
    lv_obj_set_size(back_btn, 80, 40);
    lv_obj_set_style_bg_color(back_btn, lv_color_hex(COLOR_BLACK), 0);
    lv_obj_set_style_bg_opa(back_btn, LV_OPA_TRANSP, 0); //< 设置按钮背景为半透明白色
    lv_obj_set_style_border_width(back_btn, 0, 0);      //< 设置按钮无边框
    lv_obj_set_style_radius(back_btn, 0, 0);            //< 设置按钮无圆角
    lv_obj_align(back_btn, LV_ALIGN_RIGHT_MID, 0, 0);
    lv_obj_t *back_label = lv_label_create(back_btn);
    lv_obj_set_style_text_color(back_label, lv_color_hex(COLOR_BLACK), 0);
    lv_obj_set_style_text_font(back_label, &lv_font_montserrat_16, 0);
    lv_label_set_text(back_label, LV_SYMBOL_NEW_LINE);
    lv_obj_center(back_label);
    lv_obj_add_event_cb(back_btn, btn_back_event_cb, LV_EVENT_CLICKED, NULL);

    //多任务按钮
    lv_obj_t *multitask_btn = lv_btn_create(nav_bar);
    lv_obj_set_size(multitask_btn, 80, 40);
    lv_obj_set_style_bg_color(multitask_btn, lv_color_hex(COLOR_BLACK), 0);
    lv_obj_set_style_bg_opa(multitask_btn, LV_OPA_TRANSP, 0); //< 设置按钮背景为半透明白色
    lv_obj_set_style_border_width(multitask_btn, 0, 0);      //< 设置按钮无边框
    lv_obj_set_style_radius(multitask_btn, 0, 0);            //< 设置按钮无圆角
    lv_obj_align(multitask_btn, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_t *multitask_label = lv_label_create(multitask_btn);
    lv_obj_set_style_text_color(multitask_label, lv_color_hex(COLOR_BLACK), 0);
    lv_obj_set_style_text_font(multitask_label, &lv_font_montserrat_16, 0);
    lv_label_set_text(multitask_label, LV_SYMBOL_LIST);
    lv_obj_center(multitask_label);
    lv_obj_add_event_cb(multitask_btn, btn_multitask_event_cb, LV_EVENT_CLICKED, NULL);


}

//壁纸设置
void WALLPAPER_Set(char* path)
{
    lv_obj_t* wallpaper = lv_img_create(lv_scr_act());
    lv_obj_set_size(wallpaper, lv_disp_get_hor_res(disp), lv_disp_get_ver_res(disp));
    lv_image_set_src(wallpaper, path);
    lv_obj_align(wallpaper, LV_ALIGN_CENTER, 0, 0);
}


void HOME_Page_Create(void)
{
    //设置壁纸，壁纸在udisk/girl.jpg
    // WALLPAPER_Set("A:/udisk/skk.jpg");

    //创建状态栏
    STATUS_Bar_Create();

    //创建导航栏
    NAV_Bar_Create();
}




void btn_game_event_cb(lv_event_t* e)
{
    // 这里可以添加点击游戏按钮后的逻辑，例如切换到游戏界面
    fprintf(stderr, "Game button clicked!\n");
    //GAME_Page_Create();
}

void APP_Panel_Create(void)
{
    //APP放置面板
    lv_obj_t* app_panel = lv_obj_create(lv_scr_act());
    lv_obj_set_size(app_panel, lv_disp_get_hor_res(disp), lv_disp_get_ver_res(disp) - 80);
    lv_obj_align(app_panel, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_arc_opa(app_panel, LV_OPA_TRANSP, 0);  //< 设置背景为半透明
    lv_obj_set_style_bg_opa(app_panel, LV_OPA_TRANSP, 0);   //< 设置背景为半透明
    lv_obj_set_style_border_width(app_panel, 0, 0);         //< 设置无边框
    lv_obj_set_style_radius(app_panel, 0, 0);             //< 设置无圆角

    //APP入口图标按键，点击切换为游戏界面，图标在udisk/app_icon.png
    lv_obj_t* app_btn = lv_btn_create(app_panel);
    lv_obj_set_size(app_btn, 100, 100);
    lv_obj_align(app_btn, LV_ALIGN_CENTER, 0, 0);
    lv_obj_t* app_icon = lv_img_create(app_btn);
    lv_image_set_src(app_icon, "A:/udisk/app_icon.png");
    lv_obj_center(app_icon);
    //点击事件回调函数，切换到游戏界面
    lv_obj_add_event_cb(app_btn, btn_game_event_cb, LV_EVENT_CLICKED, NULL);

}
































































// #define DRM_DEVICE "/dev/dri/card0"
// #define EVDEV_DEVICE "/dev/input/event0"

// lv_disp_t* disp;
// lv_indev_t* indev;
// // 初始化 LVGL
// lv_init();

// // 初始化 DRM 显示驱动
// disp = lv_linux_drm_create();
// lv_linux_drm_set_file(disp, DRM_DEVICE, -1);
// if (disp == NULL) {
//     fprintf(stderr, "Failed to initialize DRM display driver\n");
//     return -1;
// }
// // 初始化 evdev 输入驱动
// indev = lv_evdev_create(LV_INDEV_TYPE_POINTER, EVDEV_DEVICE);
// if (indev == NULL) {
//     fprintf(stderr, "Failed to initialize evdev input driver\n");
//     return -1;
// }
// //显示一个可点击的按钮
// lv_obj_t* btn = lv_btn_create(lv_scr_act());
// lv_obj_set_size(btn, 200, 100);
// lv_obj_center(btn);
// lv_obj_t* label = lv_label_create(btn);
// lv_label_set_text(label, "Click Me");
// lv_obj_center(label);
