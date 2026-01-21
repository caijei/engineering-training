#include "Car_Dashboard.h"
#include "img_photo.h"
#include "../mode/User_Lvgl_Dashboard.h"

// LED控制宏定义
#ifndef LED1
#define LED1 0
#endif
#ifndef LED2
#define LED2 1
#endif
#ifndef LED_ON
#define LED_ON 1
#endif
#ifndef LED_OFF
#define LED_OFF 0
#endif

// 全局容器
static lv_obj_t * car_ui_cont = NULL;

// 仪表盘对象
lv_obj_t * Speed_Da                = NULL;
lv_obj_t * Speed_Label             = NULL;
lv_meter_indicator_t * Speed_indic = NULL;
lv_meter_scale_t * Speed_scale     = NULL;

lv_obj_t * RPM_Da                = NULL;
lv_obj_t * RPM_Label             = NULL;
lv_meter_indicator_t * RPM_indic = NULL;
lv_meter_scale_t * RPM_scale     = NULL;

// 详细数据标签
lv_obj_t * Odo_Label  = NULL;
lv_obj_t * Fuel_Label = NULL;

// 【新增】档位、水温、电压
lv_obj_t * Gear_Label = NULL;
lv_obj_t * Temp_Bar   = NULL;
lv_obj_t * Volt_Bar   = NULL;

// 转向灯与按钮
lv_obj_t * Left_Turn_LED  = NULL;
lv_obj_t * Right_Turn_LED = NULL;
lv_obj_t * Speed_Add_btn  = NULL;
lv_obj_t * Speed_Sub_btn  = NULL;
lv_obj_t * Left_Turn_btn  = NULL;
lv_obj_t * Right_Turn_btn = NULL;
lv_obj_t * car_icon       = NULL;

// 变量
float speed_value         = 0;
float rpm_value           = 0;
float total_mileage       = 12580.5;
float fuel_avg            = 7.8;
bool left_turn_on         = false;
bool right_turn_on        = false;
static bool is_sport_mode = false; // 运动模式状态标志

lv_timer_t * turn_blink_timer = NULL;

// ================== 动画回调函数 ==================

// 车速指针动画
static void anim_speed_cb(void * var, int32_t v)
{
    lv_meter_set_indicator_value(Speed_Da, Speed_indic, v);
}

// 转速指针动画
static void anim_rpm_cb(void * var, int32_t v)
{
    lv_meter_set_indicator_value(RPM_Da, RPM_indic, v);
}

// 【新增功能】开机自检扫表动画
static void play_startup_animation(void)
{
    // 1. 车速表动画
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, Speed_indic);
    lv_anim_set_exec_cb(&a, (lv_anim_exec_xcb_t)anim_speed_cb);
    lv_anim_set_values(&a, 0, 220);      // 从0扫到220
    lv_anim_set_time(&a, 1200);          // 用时1.2秒
    lv_anim_set_playback_time(&a, 1200); // 倒放时间（扫回去）
    lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out);
    lv_anim_start(&a);

    // 2. 转速表动画
    lv_anim_set_var(&a, RPM_indic);
    lv_anim_set_exec_cb(&a, (lv_anim_exec_xcb_t)anim_rpm_cb);
    lv_anim_set_values(&a, 0, 8000); // 从0扫到8000
    lv_anim_start(&a);
}

// ================== 辅助功能函数 ==================

static void create_meter_knob(lv_obj_t * meter)
{
    lv_obj_t * knob = lv_obj_create(meter);
    lv_obj_set_size(knob, 24, 24);
    lv_obj_set_style_radius(knob, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(knob, lv_color_hex(0x202020), 0);
    lv_obj_set_style_bg_grad_color(knob, lv_color_hex(0x101010), 0);
    lv_obj_set_style_bg_grad_dir(knob, LV_GRAD_DIR_VER, 0);
    lv_obj_set_style_border_width(knob, 2, 0);
    lv_obj_set_style_border_color(knob, lv_color_hex(0x606060), 0);
    lv_obj_center(knob);
}

// 更新车速表 (包含档位逻辑 和 运动模式变色)
void Update_Speed_Value(float value)
{
    if(Speed_Da && Speed_indic) {
        if(value < 0) value = 0;
        if(value > 220) value = 220;

        speed_value = value;
        lv_meter_set_indicator_value(Speed_Da, Speed_indic, (int32_t)value);

        // --- 1. 档位显示逻辑 (PRND) ---
        if(Gear_Label) {
            if(value == 0) {
                lv_label_set_text(Gear_Label, "P");
                lv_obj_set_style_text_color(Gear_Label, lv_color_hex(0x00FF00), 0); // 绿色停车
                lv_obj_set_style_border_color(Gear_Label, lv_color_hex(0x00FF00), 0);
            } else {
                lv_label_set_text(Gear_Label, "D");
                lv_obj_set_style_text_color(Gear_Label, lv_color_hex(0xFFFFFF), 0); // 白色行车
                lv_obj_set_style_border_color(Gear_Label, lv_color_hex(0xFFFFFF), 0);
            }
        }

        // --- 2. 运动模式变色逻辑 (>120km/h) ---
        if(value > 120 && !is_sport_mode) {
            // 进入激进模式：变红
            is_sport_mode = true;
            // 车速表变红
            lv_obj_set_style_text_color(Speed_Da, lv_color_hex(0xFF4500), LV_PART_TICKS);  // 刻度红
            lv_obj_set_style_border_color(Speed_Da, lv_color_hex(0xFF0000), LV_PART_MAIN); // 边框红
            lv_obj_set_style_text_color(Speed_Label, lv_color_hex(0xFF0000), 0);           // 数字红
            // 转速表也跟着变红
            lv_obj_set_style_text_color(RPM_Da, lv_color_hex(0xFF4500), LV_PART_TICKS);
            lv_obj_set_style_border_color(RPM_Da, lv_color_hex(0xFF0000), LV_PART_MAIN);

        } else if(value <= 120 && is_sport_mode) {
            // 恢复普通模式：变蓝/青
            is_sport_mode = false;
            // 恢复车速表
            lv_obj_set_style_text_color(Speed_Da, lv_color_hex(0x00BFFF), LV_PART_TICKS);
            lv_obj_set_style_border_color(Speed_Da, lv_color_hex(0x00BFFF), LV_PART_MAIN);
            lv_obj_set_style_text_color(Speed_Label, lv_color_hex(0xFFFFFF), 0);
            // 恢复转速表
            lv_obj_set_style_text_color(RPM_Da, lv_color_hex(0xFF00FF), LV_PART_TICKS);
            lv_obj_set_style_border_color(RPM_Da, lv_color_hex(0xFF00FF), LV_PART_MAIN);
        }

        if(Speed_Label) {
            char buf[32];
            snprintf(buf, sizeof(buf), "%.0f", value);
            lv_label_set_text(Speed_Label, buf);
        }

        // 模拟里程增加
        if(value > 0) {
            total_mileage += (value / 3600.0f) * 0.05f;
            if(Odo_Label) {
                char odo_buf[32];
                snprintf(odo_buf, sizeof(odo_buf), "ODO: %06.1f km", total_mileage);
                lv_label_set_text(Odo_Label, odo_buf);
            }
        }

        // 联动转速
        rpm_value = (value / 220.0f) * 7000.0f + (rand() % 200);
        if(speed_value == 0) rpm_value = 0;
        if(rpm_value > 8000) rpm_value = 8000;
        Update_RPM_Value(rpm_value);
    }
}

// 更新转速表
void Update_RPM_Value(float value)
{
    if(RPM_Da && RPM_indic) {
        if(value < 0) value = 0;
        if(value > 8000) value = 8000;

        rpm_value = value;
        lv_meter_set_indicator_value(RPM_Da, RPM_indic, (int32_t)value);

        if(RPM_Label) {
            char buf[32];
            snprintf(buf, sizeof(buf), "%.0f", value);
            lv_label_set_text(RPM_Label, buf);
        }

        if(Fuel_Label) {
            float current_fuel;
            if(value < 500)
                current_fuel = 0.0;
            else
                current_fuel = 6.0f + (value / 8000.0f) * 10.0f + (rand() % 10) / 10.0f;

            char fuel_buf[32];
            snprintf(fuel_buf, sizeof(fuel_buf), "FUEL: %.1f L/100km", current_fuel);
            lv_label_set_text(Fuel_Label, fuel_buf);
        }
    }
}

// 转向灯闪烁回调
static void turn_blink_cb(lv_timer_t * timer)
{
    if(left_turn_on && Left_Turn_LED) {
        lv_opa_t opa = lv_obj_get_style_opa(Left_Turn_LED, LV_PART_MAIN);
        lv_obj_set_style_opa(Left_Turn_LED, opa == 255 ? 50 : 255, LV_PART_MAIN);
    }
    if(right_turn_on && Right_Turn_LED) {
        lv_opa_t opa = lv_obj_get_style_opa(Right_Turn_LED, LV_PART_MAIN);
        lv_obj_set_style_opa(Right_Turn_LED, opa == 255 ? 50 : 255, LV_PART_MAIN);
    }
}

// 切换左转向灯
void Toggle_Left_Turn(void)
{
    left_turn_on = !left_turn_on;
    if(left_turn_on && right_turn_on) {
        right_turn_on = false;
        if(Right_Turn_LED) {
            lv_obj_set_style_bg_color(Right_Turn_LED, lv_color_hex(0x303030), LV_PART_MAIN);
            lv_obj_set_style_opa(Right_Turn_LED, 255, LV_PART_MAIN);
        }
        led_ctrl((s32)LED2, (s32)LED_OFF);
    }

    if(left_turn_on)
        led_ctrl((s32)LED1, (s32)LED_ON);
    else
        led_ctrl((s32)LED1, (s32)LED_OFF);

    if(Left_Turn_LED) {
        if(left_turn_on) {
            lv_obj_set_style_bg_color(Left_Turn_LED, lv_color_hex(0xFFA500), LV_PART_MAIN);
        } else {
            lv_obj_set_style_bg_color(Left_Turn_LED, lv_color_hex(0x303030), LV_PART_MAIN);
        }
    }
}

// 切换右转向灯
void Toggle_Right_Turn(void)
{
    right_turn_on = !right_turn_on;
    if(right_turn_on && left_turn_on) {
        left_turn_on = false;
        if(Left_Turn_LED) {
            lv_obj_set_style_bg_color(Left_Turn_LED, lv_color_hex(0x303030), LV_PART_MAIN);
        }
        led_ctrl((s32)LED1, (s32)LED_OFF);
    }

    if(right_turn_on)
        led_ctrl((s32)LED2, (s32)LED_ON);
    else
        led_ctrl((s32)LED2, (s32)LED_OFF);

    if(Right_Turn_LED) {
        if(right_turn_on) {
            lv_obj_set_style_bg_color(Right_Turn_LED, lv_color_hex(0xFFA500), LV_PART_MAIN);
        } else {
            lv_obj_set_style_bg_color(Right_Turn_LED, lv_color_hex(0x303030), LV_PART_MAIN);
        }
    }
}

// 事件回调
static void Speed_Add_Event_cb(lv_event_t * e)
{
    if(lv_event_get_code(e) == LV_EVENT_CLICKED || lv_event_get_code(e) == LV_EVENT_PRESSING) {
        speed_value += 5;
        if(speed_value > 220) speed_value = 220;
        Update_Speed_Value(speed_value);
    }
}

static void Speed_Sub_Event_cb(lv_event_t * e)
{
    if(lv_event_get_code(e) == LV_EVENT_CLICKED || lv_event_get_code(e) == LV_EVENT_PRESSING) {
        speed_value -= 5;
        if(speed_value < 0) speed_value = 0;
        Update_Speed_Value(speed_value);
    }
}

static void Left_Turn_Event_cb(lv_event_t * e)
{
    if(lv_event_get_code(e) == LV_EVENT_CLICKED) Toggle_Left_Turn();
}

static void Right_Turn_Event_cb(lv_event_t * e)
{
    if(lv_event_get_code(e) == LV_EVENT_CLICKED) Toggle_Right_Turn();
}

static void Exit_Button_Handler(lv_event_t * e)
{
    if(lv_event_get_code(e) == LV_EVENT_CLICKED) {
        if(turn_blink_timer) {
            lv_timer_del(turn_blink_timer);
            turn_blink_timer = NULL;
        }
        led_ctrl((s32)LED1, (s32)LED_OFF);
        led_ctrl((s32)LED2, (s32)LED_OFF);
        left_turn_on  = false;
        right_turn_on = false;

        if(car_ui_cont != NULL) {
            lv_obj_del(car_ui_cont);
            car_ui_cont = NULL;
        }

        if(dashboard_screen != NULL) {
            lv_scr_load(dashboard_screen);
        } else {
            Create_Dashboard_Gui(NULL);
        }
    }
}

// ================== 主界面创建函数 ==================
void Car_Dashboard_Gui(void)
{
    // 1. 创建全屏容器
    car_ui_cont = lv_obj_create(lv_scr_act());
    lv_obj_set_size(car_ui_cont, 1024, 600);
    lv_obj_set_style_bg_color(car_ui_cont, lv_color_hex(0x050505), 0);
    lv_obj_set_style_bg_grad_color(car_ui_cont, lv_color_hex(0x1a1a1a), 0);
    lv_obj_set_style_bg_grad_dir(car_ui_cont, LV_GRAD_DIR_VER, 0);
    lv_obj_set_style_border_width(car_ui_cont, 0, 0);
    lv_obj_center(car_ui_cont);

    // ========== 2. 创建车速表 (左) ==========
    Speed_Da = lv_meter_create(car_ui_cont);
    lv_obj_set_size(Speed_Da, 380, 380);
    lv_obj_align(Speed_Da, LV_ALIGN_LEFT_MID, 50, -20);
    lv_obj_set_style_bg_color(Speed_Da, lv_color_hex(0x0a0a0a), LV_PART_MAIN);
    lv_obj_set_style_radius(Speed_Da, 190, LV_PART_MAIN);
    lv_obj_set_style_border_width(Speed_Da, 4, LV_PART_MAIN);
    lv_obj_set_style_border_color(Speed_Da, lv_color_hex(0x00BFFF), LV_PART_MAIN); // 默认蓝色

    // 刻度
    Speed_scale = lv_meter_add_scale(Speed_Da);
    lv_meter_set_scale_range(Speed_Da, Speed_scale, 0, 220, 240, 150);
    lv_meter_set_scale_ticks(Speed_Da, Speed_scale, 45, 2, 12, lv_color_hex(0x0080FF));
    lv_meter_set_scale_major_ticks(Speed_Da, Speed_scale, 4, 4, 18, lv_color_hex(0x00FFFF), 25);
    // 刻度文字默认蓝色
    lv_obj_set_style_text_color(Speed_Da, lv_color_hex(0x00BFFF), LV_PART_TICKS);

    // 渐变弧线
    lv_meter_indicator_t * arc_indic = lv_meter_add_arc(Speed_Da, Speed_scale, 8, lv_color_hex(0x0080FF), 0);
    lv_meter_set_indicator_start_value(Speed_Da, arc_indic, 0);
    lv_meter_set_indicator_end_value(Speed_Da, arc_indic, 220);

    // 指针
    Speed_indic = lv_meter_add_needle_line(Speed_Da, Speed_scale, 8, lv_color_hex(0xFF3030), -15);
    create_meter_knob(Speed_Da);

    // 车速数字
    Speed_Label = lv_label_create(Speed_Da);
    lv_label_set_text(Speed_Label, "0");
    lv_obj_set_style_text_font(Speed_Label, &lv_font_montserrat_48, 0);
    lv_obj_set_style_text_color(Speed_Label, lv_color_hex(0xFFFFFF), 0);
    lv_obj_align(Speed_Label, LV_ALIGN_CENTER, 0, 0);

    // 单位 km/h
    lv_obj_t * speed_unit = lv_label_create(Speed_Da);
    lv_label_set_text(speed_unit, "KM/H");
    lv_obj_set_style_text_font(speed_unit, &lv_font_montserrat_24, 0);
    lv_obj_set_style_text_color(speed_unit, lv_color_hex(0x00BFFF), 0);
    lv_obj_align(speed_unit, LV_ALIGN_CENTER, 0, 50);

    // 里程显示
    Odo_Label = lv_label_create(Speed_Da);
    lv_label_set_text(Odo_Label, "ODO: 12580.5 km");
    lv_obj_set_style_text_font(Odo_Label, &lv_font_montserrat_20, 0);
    lv_obj_set_style_text_color(Odo_Label, lv_color_hex(0x00BFFF), 0);
    lv_obj_set_style_bg_color(Odo_Label, lv_color_hex(0x1a1a1a), 0);
    lv_obj_set_style_bg_opa(Odo_Label, LV_OPA_90, 0);
    lv_obj_set_style_pad_all(Odo_Label, 6, 0);
    lv_obj_align(Odo_Label, LV_ALIGN_BOTTOM_MID, 0, -40);

    // ========== 3. 创建转速表 (右) ==========
    RPM_Da = lv_meter_create(car_ui_cont);
    lv_obj_set_size(RPM_Da, 380, 380);
    lv_obj_align(RPM_Da, LV_ALIGN_RIGHT_MID, -50, -20);
    lv_obj_set_style_bg_color(RPM_Da, lv_color_hex(0x0a0a0a), LV_PART_MAIN);
    lv_obj_set_style_radius(RPM_Da, 190, LV_PART_MAIN);
    lv_obj_set_style_border_width(RPM_Da, 4, LV_PART_MAIN);
    lv_obj_set_style_border_color(RPM_Da, lv_color_hex(0xFF00FF), LV_PART_MAIN); // 默认紫色

    RPM_scale = lv_meter_add_scale(RPM_Da);
    lv_meter_set_scale_range(RPM_Da, RPM_scale, 0, 8000, 240, 150);
    lv_meter_set_scale_ticks(RPM_Da, RPM_scale, 41, 2, 12, lv_color_hex(0xFF00FF));
    lv_meter_set_scale_major_ticks(RPM_Da, RPM_scale, 5, 4, 18, lv_color_hex(0xFF80FF), 25);
    // 默认文字紫色
    lv_obj_set_style_text_color(RPM_Da, lv_color_hex(0xFF00FF), LV_PART_TICKS);

    // 红色警戒区
    lv_meter_indicator_t * indic_red_zone = lv_meter_add_arc(RPM_Da, RPM_scale, 8, lv_color_hex(0xFF0000), 0);
    lv_meter_set_indicator_start_value(RPM_Da, indic_red_zone, 6000);
    lv_meter_set_indicator_end_value(RPM_Da, indic_red_zone, 8000);

    RPM_indic = lv_meter_add_needle_line(RPM_Da, RPM_scale, 8, lv_color_hex(0xFF3030), -15);
    create_meter_knob(RPM_Da);

    RPM_Label = lv_label_create(RPM_Da);
    lv_label_set_text(RPM_Label, "0");
    lv_obj_set_style_text_font(RPM_Label, &lv_font_montserrat_48, 0);
    lv_obj_set_style_text_color(RPM_Label, lv_color_hex(0xFFFFFF), 0);
    lv_obj_align(RPM_Label, LV_ALIGN_CENTER, 0, 0);

    lv_obj_t * rpm_unit = lv_label_create(RPM_Da);
    lv_label_set_text(rpm_unit, "RPM");
    lv_obj_set_style_text_font(rpm_unit, &lv_font_montserrat_24, 0);
    lv_obj_set_style_text_color(rpm_unit, lv_color_hex(0xFF00FF), 0);
    lv_obj_align(rpm_unit, LV_ALIGN_CENTER, 0, 50);

    Fuel_Label = lv_label_create(RPM_Da);
    lv_label_set_text(Fuel_Label, "FUEL: 7.8 L/100km");
    lv_obj_set_style_text_font(Fuel_Label, &lv_font_montserrat_20, 0);
    lv_obj_set_style_text_color(Fuel_Label, lv_color_hex(0xFF00FF), 0);
    lv_obj_set_style_bg_color(Fuel_Label, lv_color_hex(0x1a1a1a), 0);
    lv_obj_set_style_bg_opa(Fuel_Label, LV_OPA_90, 0);
    lv_obj_set_style_pad_all(Fuel_Label, 6, 0);
    lv_obj_align(Fuel_Label, LV_ALIGN_BOTTOM_MID, 0, -40);

    // ========== 4. 车辆状态图标与新功能 ==========
    car_icon = lv_obj_create(car_ui_cont);
    lv_obj_set_size(car_icon, 150, 220);
    lv_obj_center(car_icon);
    lv_obj_set_style_bg_color(car_icon, lv_color_hex(0x0a0a0a), 0);
    lv_obj_set_style_border_color(car_icon, lv_color_hex(0x404040), 0);
    lv_obj_set_style_border_width(car_icon, 3, 0);
    lv_obj_set_style_radius(car_icon, 25, 0);

    lv_obj_t * car_emoji = lv_label_create(car_icon);
    lv_label_set_text(car_emoji, "🚗");
    lv_obj_set_style_text_font(car_emoji, &lv_font_montserrat_48, 0);
    lv_obj_center(car_emoji);

    // --- 【新增】档位显示 PRND ---
    Gear_Label = lv_label_create(car_ui_cont);
    lv_label_set_text(Gear_Label, "P");
    lv_obj_set_style_text_font(Gear_Label, &lv_font_montserrat_48, 0);
    lv_obj_set_style_text_color(Gear_Label, lv_color_hex(0x00FF00), 0);
    lv_obj_set_style_bg_color(Gear_Label, lv_color_hex(0x202020), 0);
    lv_obj_set_style_bg_opa(Gear_Label, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(Gear_Label, 8, 0);
    lv_obj_set_style_pad_all(Gear_Label, 8, 0);
    lv_obj_set_style_border_width(Gear_Label, 2, 0);
    lv_obj_set_style_border_color(Gear_Label, lv_color_hex(0x00FF00), 0);
    lv_obj_align_to(Gear_Label, car_icon, LV_ALIGN_OUT_TOP_MID, 0, -15);

    // --- 【新增】水温表 (Temp) ---
    Temp_Bar = lv_bar_create(car_ui_cont);
    lv_obj_set_size(Temp_Bar, 200, 15);
    lv_obj_align(Temp_Bar, LV_ALIGN_BOTTOM_LEFT, 60, -130);
    lv_bar_set_range(Temp_Bar, 0, 120);
    lv_bar_set_value(Temp_Bar, 90, LV_ANIM_ON); // 默认90
    lv_obj_set_style_bg_color(Temp_Bar, lv_color_hex(0x303030), LV_PART_MAIN);
    lv_obj_set_style_bg_color(Temp_Bar, lv_color_hex(0xFF4500), LV_PART_INDICATOR); // 橙红色

    lv_obj_t * temp_txt = lv_label_create(car_ui_cont);
    lv_label_set_text(temp_txt, "TEMP 90°C");
    lv_obj_set_style_text_color(temp_txt, lv_color_hex(0xE0E0E0), 0);
    lv_obj_align_to(temp_txt, Temp_Bar, LV_ALIGN_OUT_TOP_LEFT, 0, -5);

    // --- 【新增】电压表 (Volt) ---
    Volt_Bar = lv_bar_create(car_ui_cont);
    lv_obj_set_size(Volt_Bar, 200, 15);
    lv_obj_align(Volt_Bar, LV_ALIGN_BOTTOM_RIGHT, -60, -130);
    lv_bar_set_range(Volt_Bar, 0, 18);
    lv_bar_set_value(Volt_Bar, 14, LV_ANIM_ON); // 默认14V
    lv_obj_set_style_bg_color(Volt_Bar, lv_color_hex(0x303030), LV_PART_MAIN);
    lv_obj_set_style_bg_color(Volt_Bar, lv_color_hex(0xFFD700), LV_PART_INDICATOR); // 金色

    lv_obj_t * volt_txt = lv_label_create(car_ui_cont);
    lv_label_set_text(volt_txt, "BATT 14.2V");
    lv_obj_set_style_text_color(volt_txt, lv_color_hex(0xE0E0E0), 0);
    lv_obj_align_to(volt_txt, Volt_Bar, LV_ALIGN_OUT_TOP_RIGHT, 0, -5);

    // ========== 5. 转向灯 ==========
    // 左灯
    Left_Turn_LED = lv_obj_create(car_ui_cont);
    lv_obj_set_size(Left_Turn_LED, 60, 60);
    lv_obj_align_to(Left_Turn_LED, car_icon, LV_ALIGN_OUT_LEFT_TOP, -25, 25);
    lv_obj_set_style_radius(Left_Turn_LED, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(Left_Turn_LED, lv_color_hex(0x303030), 0);
    lv_obj_set_style_border_width(Left_Turn_LED, 3, 0);
    lv_obj_set_style_border_color(Left_Turn_LED, lv_color_hex(0xFFA500), 0);

    lv_obj_t * l_arrow = lv_label_create(Left_Turn_LED);
    lv_label_set_text(l_arrow, LV_SYMBOL_LEFT);
    lv_obj_set_style_text_color(l_arrow, lv_color_white(), 0);
    lv_obj_center(l_arrow);

    // 右灯
    Right_Turn_LED = lv_obj_create(car_ui_cont);
    lv_obj_set_size(Right_Turn_LED, 60, 60);
    lv_obj_align_to(Right_Turn_LED, car_icon, LV_ALIGN_OUT_RIGHT_TOP, 25, 25);
    lv_obj_set_style_radius(Right_Turn_LED, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(Right_Turn_LED, lv_color_hex(0x303030), 0);
    lv_obj_set_style_border_width(Right_Turn_LED, 3, 0);
    lv_obj_set_style_border_color(Right_Turn_LED, lv_color_hex(0xFFA500), 0);

    lv_obj_t * r_arrow = lv_label_create(Right_Turn_LED);
    lv_label_set_text(r_arrow, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(r_arrow, lv_color_white(), 0);
    lv_obj_center(r_arrow);

    // ========== 6. 按钮区域 ==========
    // 构造四个按钮，代码与之前类似但略微精简

    // LEFT
    Left_Turn_btn = lv_btn_create(car_ui_cont);
    lv_obj_set_size(Left_Turn_btn, 100, 70);
    lv_obj_align(Left_Turn_btn, LV_ALIGN_BOTTOM_LEFT, 40, -40);
    lv_obj_set_style_bg_color(Left_Turn_btn, lv_color_hex(0x333333), 0);
    lv_obj_add_event_cb(Left_Turn_btn, Left_Turn_Event_cb, LV_EVENT_ALL, NULL);
    lv_obj_t * l_lbl = lv_label_create(Left_Turn_btn);
    lv_label_set_text(l_lbl, "LEFT");
    lv_obj_center(l_lbl);

    // RIGHT
    Right_Turn_btn = lv_btn_create(car_ui_cont);
    lv_obj_set_size(Right_Turn_btn, 100, 70);
    lv_obj_align(Right_Turn_btn, LV_ALIGN_BOTTOM_RIGHT, -40, -40);
    lv_obj_set_style_bg_color(Right_Turn_btn, lv_color_hex(0x333333), 0);
    lv_obj_add_event_cb(Right_Turn_btn, Right_Turn_Event_cb, LV_EVENT_ALL, NULL);
    lv_obj_t * r_lbl = lv_label_create(Right_Turn_btn);
    lv_label_set_text(r_lbl, "RIGHT");
    lv_obj_center(r_lbl);

    // BRAKE
    Speed_Sub_btn = lv_btn_create(car_ui_cont);
    lv_obj_set_size(Speed_Sub_btn, 140, 90);
    lv_obj_align(Speed_Sub_btn, LV_ALIGN_BOTTOM_MID, -90, -40);
    lv_obj_set_style_bg_color(Speed_Sub_btn, lv_color_hex(0x8B0000), 0);
    lv_obj_add_event_cb(Speed_Sub_btn, Speed_Sub_Event_cb, LV_EVENT_ALL, NULL);
    lv_obj_t * sub_lbl = lv_label_create(Speed_Sub_btn);
    lv_label_set_text(sub_lbl, "BRAKE");
    lv_obj_set_style_text_font(sub_lbl, &lv_font_montserrat_24, 0);
    lv_obj_center(sub_lbl);

    // GAS
    Speed_Add_btn = lv_btn_create(car_ui_cont);
    lv_obj_set_size(Speed_Add_btn, 140, 90);
    lv_obj_align(Speed_Add_btn, LV_ALIGN_BOTTOM_MID, 90, -40);
    lv_obj_set_style_bg_color(Speed_Add_btn, lv_color_hex(0x006400), 0);
    lv_obj_add_event_cb(Speed_Add_btn, Speed_Add_Event_cb, LV_EVENT_ALL, NULL);
    lv_obj_t * add_lbl = lv_label_create(Speed_Add_btn);
    lv_label_set_text(add_lbl, "GAS");
    lv_obj_set_style_text_font(add_lbl, &lv_font_montserrat_24, 0);
    lv_obj_center(add_lbl);

    // EXIT
    lv_obj_t * exit_btn = lv_btn_create(car_ui_cont);
    lv_obj_set_size(exit_btn, 100, 50);
    lv_obj_align(exit_btn, LV_ALIGN_TOP_LEFT, 30, 30);
    lv_obj_set_style_bg_color(exit_btn, lv_color_hex(0xCC0000), 0);
    lv_obj_add_event_cb(exit_btn, Exit_Button_Handler, LV_EVENT_CLICKED, NULL);
    lv_obj_t * exit_label = lv_label_create(exit_btn);
    lv_label_set_text(exit_label, "BACK");
    lv_obj_center(exit_label);

    // ========== 7. 启动 ==========
    turn_blink_timer = lv_timer_create(turn_blink_cb, 500, NULL);
    Update_Speed_Value(0); // 确保档位显示正确
    Update_RPM_Value(0);

    // 【新增】播放开机动画
    play_startup_animation();
}