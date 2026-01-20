#ifndef __USER_LVGL_VIDEO_MODE_GUI_H
#define __USER_LVGL_VIDEO_MODE_GUI_H

#include "lvgl/lvgl.h"
#include "User_Video_Mode.h"

// 声明视频播放GUI创建函数
void Video_Mode_Gui(lv_style_t *font_style);

// 声明视频控制按钮回调函数
static void Play_Button_Event_Handler(lv_event_t * e);
static void Stop_Button_Event_Handler(lv_event_t * e);
static void Prev_Button_Event_Handler(lv_event_t * e);
static void Next_Button_Event_Handler(lv_event_t * e);
static void Exit_Button_Event_Handler(lv_event_t * e);

#endif