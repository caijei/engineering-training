#ifndef __CAR_DASHBOARD_H
#define __CAR_DASHBOARD_H
#include "LVGL_Mode_GUI.h"
#include "Freetype_Font_Init.h"
#include "lvgl/lvgl.h"
#include "mode/LED.h"

// void Car_Dashboard_Gui(lv_style_t * style);

// #endif
extern lv_obj_t * Speed_Da;                // 车速表
extern lv_obj_t * Speed_Label;             // 车速数字
extern lv_meter_indicator_t * Speed_indic; // 车速指针

extern lv_obj_t * RPM_Da;                // 转速表
extern lv_obj_t * RPM_Label;             // 转速数字
extern lv_meter_indicator_t * RPM_indic; // 转速指针

// 转向灯对象
extern lv_obj_t * Left_Turn_LED;  // 左转向灯
extern lv_obj_t * Right_Turn_LED; // 右转向灯

// 控制按钮
extern lv_obj_t * Speed_Add_btn;  // 加速按钮
extern lv_obj_t * Speed_Sub_btn;  // 减速按钮
extern lv_obj_t * Left_Turn_btn;  // 左转向按钮
extern lv_obj_t * Right_Turn_btn; // 右转向按钮

// 数值变量
extern float speed_value;  // 车速值
extern float rpm_value;    // 转速值
extern bool left_turn_on;  // 左转向灯状态
extern bool right_turn_on; // 右转向灯状态

// 函数声明
void Car_Dashboard_Gui(void);
void Update_Speed_Value(float value);
void Update_RPM_Value(float value);
void Toggle_Left_Turn(void);
void Toggle_Right_Turn(void);

#endif // CAR_DASHBOARD_H
