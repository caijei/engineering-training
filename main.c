#include "lvgl/lvgl.h"
#include "lvgl/demos/lv_demos.h"
#include "lv_drivers/display/fbdev.h"
#include "lv_drivers/indev/evdev.h"
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <sys/time.h>
#include <stdio.h>

// 引入各模块头文件
#include "mode/buzzer.h"
#include "mode/LED.h"
#include "mode/LVGL_Mode_GUI.h"
#include "mode/img_photo.h"
#include "mode/Freetype_Font_Init.h"
#include "mode/Car_Dashboard.h"
#include "mode/LVGL_Music_Gui.h"
#include "Video/User_Lvgl_Video_Mode_Gui.h"
#include "Video/User_Video_Mode.h"
#include "mode/User_Lvgl_Dashboard.h"
#include "mode/Settings_Mode.h"
#include "mode/Stopwatch_Mode.h"

#define DISP_BUF_SIZE (1024 * 600)

/* ================== 状态栏相关代码 (Status Bar) ================== */

static lv_obj_t * status_time_label = NULL;

// 状态栏时间刷新定时器
static void status_bar_timer_cb(lv_timer_t * timer)
{
    time_t rawtime;
    struct tm * timeinfo;
    char buffer[16];
    time(&rawtime);
    timeinfo = localtime(&rawtime);
    // 格式：HH:MM
    strftime(buffer, 16, "%H:%M", timeinfo);

    if(status_time_label) {
        lv_label_set_text(status_time_label, buffer);
    }
}

// 创建全局顶部状态栏
void Create_StatusBar(void)
{
    // 1. 在 lv_layer_top() 上创建容器
    // lv_layer_top() 是一个特殊的层，永远位于当前活动屏幕之上
    lv_obj_t * sb = lv_obj_create(lv_layer_top());
    lv_obj_set_size(sb, LV_PCT(100), 30); // 宽度100%，高度30px
    lv_obj_align(sb, LV_ALIGN_TOP_MID, 0, 0);

    // 样式：纯黑背景，无边框，无圆角
    lv_obj_set_style_bg_color(sb, lv_color_hex(0x000000), 0);
    lv_obj_set_style_bg_opa(sb, LV_OPA_COVER, 0); // 不透明，遮挡底部内容
    lv_obj_set_style_border_width(sb, 0, 0);
    lv_obj_set_style_radius(sb, 0, 0);
    lv_obj_clear_flag(sb, LV_OBJ_FLAG_SCROLLABLE); // 禁止滚动

    // 2. 中间：时间显示
    status_time_label = lv_label_create(sb);
    lv_obj_set_style_text_color(status_time_label, lv_color_white(), 0);
    lv_obj_set_style_text_font(status_time_label, &lv_font_montserrat_18, 0); // 使用清晰的系统字体
    lv_obj_center(status_time_label);

    // 立即刷新一次时间
    status_bar_timer_cb(NULL);
    // 创建定时器每秒更新时间
    lv_timer_create(status_bar_timer_cb, 1000, NULL);

    // 3. 右侧：图标区域 (WiFi, 蓝牙)
    lv_obj_t * icons_cont = lv_obj_create(sb);
    lv_obj_set_size(icons_cont, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_style_bg_opa(icons_cont, LV_OPA_TRANSP, 0); // 透明
    lv_obj_set_style_border_width(icons_cont, 0, 0);
    lv_obj_align(icons_cont, LV_ALIGN_RIGHT_MID, -10, 0);

    // 使用 Flex 布局让图标横向排列
    lv_obj_set_flex_flow(icons_cont, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(icons_cont, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_gap(icons_cont, 15, 0); // 图标间距

    // 蓝牙图标
    lv_obj_t * bt_icon = lv_label_create(icons_cont);
    lv_label_set_text(bt_icon, LV_SYMBOL_BLUETOOTH);
    lv_obj_set_style_text_color(bt_icon, lv_color_white(), 0);

    // WiFi 图标
    lv_obj_t * wifi_icon = lv_label_create(icons_cont);
    lv_label_set_text(wifi_icon, LV_SYMBOL_WIFI);
    lv_obj_set_style_text_color(wifi_icon, lv_color_white(), 0);

    // (可选) 电池图标
    lv_obj_t * bat_icon = lv_label_create(icons_cont);
    lv_label_set_text(bat_icon, LV_SYMBOL_BATTERY_3);
    lv_obj_set_style_text_color(bat_icon, lv_color_white(), 0);
}

/* ================================================================= */

/* LVGL初始化函数 */
void LVGL_Init_Mode(int LCD_WIDTH, int LCD_HEIGHT)
{
    /* LittlevGL初始化 */
    lv_init();

    /* Linux frame buffer设备初始化 */
    fbdev_init();

    /* 为LittlevGL分配缓冲区 */
    static lv_color_t buf[DISP_BUF_SIZE];

    /* 初始化缓冲区描述符 */
    static lv_disp_draw_buf_t disp_buf;
    lv_disp_draw_buf_init(&disp_buf, buf, NULL, DISP_BUF_SIZE);

    /* 初始化并注册显示驱动 */
    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.draw_buf = &disp_buf;
    disp_drv.flush_cb = fbdev_flush;
    disp_drv.hor_res  = LCD_WIDTH;
    disp_drv.ver_res  = LCD_HEIGHT;
    lv_disp_drv_register(&disp_drv);

    /* 初始化触摸屏输入设备 */
    evdev_init();
    static lv_indev_drv_t indev_drv_1;
    lv_indev_drv_init(&indev_drv_1);
    indev_drv_1.type    = LV_INDEV_TYPE_POINTER;
    indev_drv_1.read_cb = evdev_read;
    lv_indev_drv_register(&indev_drv_1);
}

/* 主函数 */
int main(void)
{
    led_init();
    buzz_init();

    /* 1. 初始化LVGL功能模块 */
    LVGL_Init_Mode(1024, 600);

    // 2. 初始化中文字体
    static lv_style_t font_style;
    Font_Init("./simfang.ttf", 26, &font_style);

    // 3. 创建全局状态栏 (始终置顶)
    Create_StatusBar();

    // 4. 进入主界面 dashboard
    Create_Dashboard_Gui(&font_style);

    /* 5. 主循环 - 处理LVGL事件 */
    while(1) {
        lv_timer_handler();
        usleep(5000); // 5ms延迟
    }

    return 0;
}

/* LVGL时间获取函数 */
uint32_t custom_tick_get(void)
{
    static uint64_t start_ms = 0;

    if(start_ms == 0) {
        struct timeval tv_start;
        gettimeofday(&tv_start, NULL);
        start_ms = (tv_start.tv_sec * 1000000 + tv_start.tv_usec) / 1000;
    }

    struct timeval tv_now;
    gettimeofday(&tv_now, NULL);
    uint64_t now_ms = (tv_now.tv_sec * 1000000 + tv_now.tv_usec) / 1000;

    return (uint32_t)(now_ms - start_ms);
}