#ifndef __USER_LVGL_DASHBOARD_H
#define __USER_LVGL_DASHBOARD_H

#include "lvgl/lvgl.h"

// 声明主界面屏幕对象，方便其他文件调用
extern lv_obj_t * dashboard_screen;

// 初始化主界面的函数
void Create_Dashboard_Gui(lv_style_t * font_style);

#endif