#ifndef _LVGL_MODE_GUI_H
#define _LVGL_MODE_GUI_H

#include "lvgl/lvgl.h"
#include "lvgl/demos/lv_demos.h"
#include "lv_drivers/display/fbdev.h"
#include "lv_drivers/indev/evdev.h"
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <sys/time.h>
#include <stdbool.h>

/* 引入您现有的驱动头文件 */
#include "mode/buzzer.h"
#include "mode/LED.h"

/* 声明初始化函数，接受字体样式参数 */
void LVGL_Mode_Gui(lv_style_t * font_style);

#endif