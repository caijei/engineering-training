#ifndef __CAR_DASHBOARD_H
#define __CAR_DASHBOARD_H

#include "LVGL_Mode_GUI.h"
#include "Freetype_Font_Init.h"
#include "lvgl/lvgl.h"
#include "mode/LED.h"

// 仪表主要对象
extern lv_obj_t * Speed_Da;                // 车速表
extern lv_obj_t * Speed_Label;             // 车速数字
extern lv_meter_indicator_t * Speed_indic; // 车速指针

extern lv_obj_t * RPM_Da;                // 转速表
extern lv_obj_t * RPM_Label;             // 转速数字
extern lv_meter_indicator_t * RPM_indic; // 转速指针

// 新增功能对象
extern lv_obj_t * Gear_Label; // 档位显示
extern lv_obj_t * Temp_Bar;   // 水温条
extern lv_obj_t * Volt_Bar;   // 电压条

// 转向灯对象
extern lv_obj_t * Left_Turn_LED;
extern lv_obj_t * Right_Turn_LED;

// 控制按钮
extern lv_obj_t * Speed_Add_btn;
extern lv_obj_t * Speed_Sub_btn;
extern lv_obj_t * Left_Turn_btn;
extern lv_obj_t * Right_Turn_btn;

// 数值变量
extern float speed_value;
extern float rpm_value;
extern bool left_turn_on;
extern bool right_turn_on;

// 函数声明
void Car_Dashboard_Gui(void);
void Update_Speed_Value(float value);
void Update_RPM_Value(float value);
void Toggle_Left_Turn(void);
void Toggle_Right_Turn(void);

#endif // CAR_DASHBOARD_H