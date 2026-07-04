#include "lvgl.h"

/* 全局控件句柄 */
static lv_obj_t * g_time_label;
static lv_obj_t * g_desktop_cont;

/* 应用信息结构体 */
typedef struct {
    const char * name;
    lv_color_t icon_color;
} app_info_t;

// 全局常量数组使用LV_COLOR_MAKE，消除常量函数调用报错
static const app_info_t page1_apps[] = {
    {"phone",  LV_COLOR_MAKE(76, 175, 80)},
    {"sms",  LV_COLOR_MAKE(33, 150, 243)},
    {"camera",  LV_COLOR_MAKE(255, 152, 0)},
    {"setting",  LV_COLOR_MAKE(96, 125, 139)},
    {"album",  LV_COLOR_MAKE(233, 30, 99)},
    {"music",  LV_COLOR_MAKE(156, 39, 180)},
    {"clock",  LV_COLOR_MAKE(0, 188, 212)},
    {"calendar",  LV_COLOR_MAKE(121, 85, 72)},
    {"file",  LV_COLOR_MAKE(255, 193, 7)},
};

static const app_info_t page2_apps[] = {
    {"clr", LV_COLOR_MAKE(63, 81, 181)},
    {"memo", LV_COLOR_MAKE(139, 195, 74)},
    {"weather",   LV_COLOR_MAKE(3, 169, 244)},
    {"map",   LV_COLOR_MAKE(76, 175, 80)},
    {"store", LV_COLOR_MAKE(255, 87, 34)},
    {"email",   LV_COLOR_MAKE(103, 58, 183)},
    {"recorder",   LV_COLOR_MAKE(244, 67, 54)},
    {"bl",   LV_COLOR_MAKE(33, 150, 243)},
    {"about",   LV_COLOR_MAKE(158, 158, 158)},
};

static const app_info_t dock_apps[] = {
    {"phone", LV_COLOR_MAKE(76, 175, 80)},
    {"sms", LV_COLOR_MAKE(33, 150, 243)},
    {"browser", LV_COLOR_MAKE(255, 152, 0)},
    {"setting", LV_COLOR_MAKE(96, 125, 139)},
};

/* 函数声明 */
static void create_status_bar(void);
static void create_desktop(void);
static void create_desktop_page(lv_obj_t * parent, const app_info_t * apps, uint8_t app_num);
static void create_dock(void);
static lv_obj_t * create_app_icon(lv_obj_t * parent, const app_info_t * app);
static void app_icon_click_cb(lv_event_t * e);
static void app_back_cb(lv_event_t * e);
static void time_update_timer(lv_timer_t * timer);

/************************
 * 入口函数：初始化整个UI
 ************************/
void lv_phone_ui_init(void)
{
    lv_obj_set_style_bg_color(lv_scr_act(), lv_color_hex(0xECEFF4), 0);

    create_status_bar();
    create_desktop();
    create_dock();

    lv_timer_create(time_update_timer, 1000, NULL);
}

/************************
 * 顶部状态栏
 ************************/
static void create_status_bar(void)
{
    lv_obj_t * status_bar = lv_obj_create(lv_scr_act());
    lv_obj_set_size(status_bar, 240, 20);
    lv_obj_align(status_bar, LV_ALIGN_TOP_MID, 0, 0);
    lv_obj_set_style_bg_color(status_bar, lv_color_hex(0x2E3440), 0);
    lv_obj_set_style_radius(status_bar, 0, 0);
    lv_obj_set_style_border_width(status_bar, 0, 0);
    lv_obj_set_style_pad_left(status_bar, 10, 0);
    lv_obj_set_style_pad_right(status_bar, 10, 0);

    lv_obj_set_layout(status_bar, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(status_bar, LV_FLEX_FLOW_ROW);
    // 标准4参数 flex 对齐：主轴两端分布、交叉居中、轨道居中
    lv_obj_set_flex_align(status_bar, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    g_time_label = lv_label_create(status_bar);
    lv_label_set_text(g_time_label, "12:30");
    lv_obj_set_style_text_color(g_time_label, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(g_time_label, &lv_font_montserrat_12, 0);

    lv_obj_t * right_info = lv_label_create(status_bar);
    lv_label_set_text(right_info, "4G 85%");
    lv_obj_set_style_text_color(right_info, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(right_info, &lv_font_montserrat_12, 0);
}

/************************
 * 可滑动桌面容器
 ************************/
static void create_desktop(void)
{
    g_desktop_cont = lv_obj_create(lv_scr_act());
    lv_obj_set_size(g_desktop_cont, 240, 245);
    lv_obj_set_pos(g_desktop_cont, 0, 20);
    lv_obj_set_style_border_width(g_desktop_cont, 0, 0);
    lv_obj_set_style_pad_all(g_desktop_cont, 0, 0);
    lv_obj_set_style_bg_opa(g_desktop_cont, 0, 0);

    lv_obj_set_scroll_dir(g_desktop_cont, LV_DIR_HOR);
    lv_obj_set_scroll_snap_x(g_desktop_cont, LV_SCROLL_SNAP_CENTER);
    lv_obj_set_scrollbar_mode(g_desktop_cont, LV_SCROLLBAR_MODE_OFF);

    create_desktop_page(g_desktop_cont, page1_apps, sizeof(page1_apps)/sizeof(app_info_t));
    create_desktop_page(g_desktop_cont, page2_apps, sizeof(page2_apps)/sizeof(app_info_t));
}

/************************
 * 创建单页桌面（网格图标）
 ************************/
static void create_desktop_page(lv_obj_t * parent, const app_info_t * apps, uint8_t app_num)
{
    static const lv_coord_t col_dsc[] = {50, 50, 50, LV_GRID_TEMPLATE_LAST};
    static const lv_coord_t row_dsc[] = {65, 65, 65, LV_GRID_TEMPLATE_LAST};

    lv_obj_t * page = lv_obj_create(parent);
    lv_obj_set_size(page, 240, 245);
    lv_obj_add_flag(page, LV_OBJ_FLAG_SNAPPABLE);
    lv_obj_set_style_border_width(page, 0, 0);
    lv_obj_set_style_bg_opa(page, 0, 0);
    lv_obj_set_style_pad_top(page, 15, 0);
    lv_obj_set_style_pad_bottom(page, 15, 0);

    lv_obj_set_layout(page, LV_LAYOUT_GRID);
    lv_obj_set_grid_dsc_array(page, col_dsc, row_dsc);
    lv_obj_set_style_pad_column(page, 20, 0);
    lv_obj_set_style_pad_row(page, 10, 0);
    lv_obj_set_style_pad_left(page, 25, 0);
    lv_obj_set_style_pad_right(page, 25, 0);

    for(uint8_t i = 0; i < app_num; i++) {
        lv_obj_t * icon = create_app_icon(page, &apps[i]);
        lv_obj_set_grid_cell(icon, LV_GRID_ALIGN_CENTER, i % 3, 1,
                             LV_GRID_ALIGN_START, i / 3, 1);
    }
}

/************************
 * 底部Dock栏
 ************************/
static void create_dock(void)
{
    lv_obj_t * dock = lv_obj_create(lv_scr_act());
    lv_obj_set_size(dock, 230, 50);
    lv_obj_align(dock, LV_ALIGN_BOTTOM_MID, 0, -5);
    lv_obj_set_style_radius(dock, 16, 0);
    lv_obj_set_style_bg_color(dock, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_bg_opa(dock, 220, 0);
    lv_obj_set_style_border_width(dock, 0, 0);
    lv_obj_set_style_pad_all(dock, 5, 0);

    lv_obj_set_layout(dock, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(dock, LV_FLEX_FLOW_ROW);
    // 标准4参数 flex 对齐：主轴环绕均分、交叉居中、轨道居中
    lv_obj_set_flex_align(dock, LV_FLEX_ALIGN_SPACE_AROUND, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    for(uint8_t i = 0; i < sizeof(dock_apps)/sizeof(app_info_t); i++) {
        lv_obj_t * icon_cont = create_app_icon(dock, &dock_apps[i]);
        lv_obj_set_size(icon_cont, 40, 40);
        lv_obj_add_flag(lv_obj_get_child(icon_cont, 1), LV_OBJ_FLAG_HIDDEN);
        lv_obj_set_size(lv_obj_get_child(icon_cont, 0), 40, 40);
    }
}

/************************
 * 创建单个应用图标
 ************************/
static lv_obj_t * create_app_icon(lv_obj_t * parent, const app_info_t * app)
{
    lv_obj_t * icon_cont = lv_obj_create(parent);
    lv_obj_set_size(icon_cont, 50, 65);
    lv_obj_set_style_border_width(icon_cont, 0, 0);
    lv_obj_set_style_pad_all(icon_cont, 0, 0);
    lv_obj_set_style_bg_opa(icon_cont, 0, 0);

    lv_obj_t * icon = lv_obj_create(icon_cont);
    lv_obj_set_size(icon, 50, 50);
    lv_obj_set_style_radius(icon, 12, 0);
    lv_obj_set_style_bg_color(icon, app->icon_color, 0);
    lv_obj_set_style_border_width(icon, 0, 0);
    lv_obj_clear_flag(icon, LV_OBJ_FLAG_CLICKABLE);

    lv_obj_t * name_label = lv_label_create(icon_cont);
    lv_label_set_text(name_label, app->name);
    lv_obj_set_style_text_font(name_label, &lv_font_montserrat_10, 0);
    lv_obj_align(name_label, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_clear_flag(name_label, LV_OBJ_FLAG_CLICKABLE);

    lv_obj_add_event_cb(icon_cont, app_icon_click_cb, LV_EVENT_CLICKED, (void *)app->name);

    return icon_cont;
}

/************************
 * 图标点击：打开应用页面
 ************************/
static void app_icon_click_cb(lv_event_t * e)
{
    const char * app_name = (const char *)lv_event_get_user_data(e);

    lv_obj_t * app_win = lv_obj_create(lv_scr_act());
    lv_obj_set_size(app_win, 240, 320);
    lv_obj_set_pos(app_win, 0, 0);
    lv_obj_set_style_bg_color(app_win, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_border_width(app_win, 0, 0);
    lv_obj_set_style_pad_all(app_win, 0, 0);

    lv_obj_t * title_bar = lv_obj_create(app_win);
    lv_obj_set_size(title_bar, 240, 30);
    lv_obj_set_style_bg_color(title_bar, lv_color_hex(0x2196F3), 0);
    lv_obj_set_style_border_width(title_bar, 0, 0);
    lv_obj_set_style_pad_left(title_bar, 8, 0);
    lv_obj_set_style_pad_right(title_bar, 8, 0);

    lv_obj_set_layout(title_bar, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(title_bar, LV_FLEX_FLOW_ROW);
    // 标题栏：主轴靠左、交叉居中、轨道居中
    lv_obj_set_flex_align(title_bar, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t * back_btn = lv_btn_create(title_bar);
    lv_obj_set_size(back_btn, 36, 20);
    lv_obj_set_style_radius(back_btn, 5, 0);
    lv_obj_set_style_bg_color(back_btn, lv_color_hex(0xFFFFFF), 0);
    lv_label_set_text(lv_label_create(back_btn), "return");
    lv_obj_set_style_text_font(lv_obj_get_child(back_btn, 0), &lv_font_montserrat_10, 0);
    lv_obj_add_event_cb(back_btn, app_back_cb, LV_EVENT_CLICKED, app_win);

    lv_obj_t * title_label = lv_label_create(title_bar);
    lv_label_set_text(title_label, app_name);
    lv_obj_set_style_text_color(title_label, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_text_font(title_label, &lv_font_montserrat_12, 0);
    lv_obj_set_flex_grow(title_label, 1);
    lv_obj_set_style_text_align(title_label, LV_TEXT_ALIGN_CENTER, 0);

    lv_obj_t * content = lv_obj_create(app_win);
    lv_obj_set_size(content, 240, 290);
    lv_obj_set_pos(content, 0, 30);
    lv_obj_set_style_border_width(content, 0, 0);
    lv_obj_set_style_pad_all(content, 15, 0);

    lv_obj_t * tip = lv_label_create(content);
    lv_label_set_text_fmt(tip, "%s 已打开\n\n这里是应用内容区\n可自定义添加控件", app_name);
    lv_obj_center(tip);
    lv_obj_set_style_text_align(tip, LV_TEXT_ALIGN_CENTER, 0);
}

/************************
 * 返回按钮：关闭应用
 ************************/
static void app_back_cb(lv_event_t * e)
{
    lv_obj_t * app_win = (lv_obj_t *)lv_event_get_user_data(e);
    lv_obj_del(app_win);
}

/************************
 * 时间更新定时器
 ************************/
static void time_update_timer(lv_timer_t * timer)
{
    static uint8_t hour = 12;
    static uint8_t min = 30;

    min++;
    if(min >= 60) {
        min = 0;
        hour++;
        if(hour >= 24) hour = 0;
    }

    char time_str[8];
    lv_snprintf(time_str, sizeof(time_str), "%02d:%02d", hour, min);
    lv_label_set_text(g_time_label, time_str);
}