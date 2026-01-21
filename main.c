#include "lvgl/lvgl.h"
#include "lvgl/demos/lv_demos.h"
#include "lv_drivers/display/fbdev.h"
#include "lv_drivers/indev/evdev.h"
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <sys/time.h>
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

#define DISP_BUF_SIZE (1024 * 600)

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
    // 假设您的字体文件是 msyh.ttc，放在根目录或指定位置
    // 如果没有字体文件，中文会显示方块
    static lv_style_t font_style;
    Font_Init("./simfang.ttf", 26, &font_style); // 路径根据实际情况修改
    // 3. 调用GUI创建函数，并传入字体样式
    //Video_Mode_Gui(&font_style);
    Create_Dashboard_Gui(&font_style);
    // Music_Mode_Gui(&font_style);
    // PNG_Mode();
    // Car_Dashboard_Gui();
    /* 4. 主循环 - 处理LVGL事件 */
    while(1) {
        lv_timer_handler();
        usleep(5000); // 5ms延迟
    }

    return 0;
}

/* LVGL时间获取函数 - 在lv_conf.h中设置为LV_TICK_CUSTOM_SYS_TIME_EXPR */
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
