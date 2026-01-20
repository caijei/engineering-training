// #include "Car_Dashboard.h"

// lv_obj_t * Da = NULL;
// lv_meter_scale_t * scale = NULL;
// lv_obj_t * Da_Label = NULL;
// lv_meter_indicator_t * indic = NULL;
// float value = 0;
// lv_obj_t * Add_btn = NULL;
// lv_obj_t * Add_btn_label = NULL;

// void Updata_Dashboard_Value(float value)
// {
//     if(Da && indic)
//     {
//         value = value;
//         if(value < 0)
//         {
//             value = 0;
//         }
//         if(value > 220)
//         {
//             value = 220;
//         }
//         lv_meter_set_indicator_value(Da, indic, (int32_t)value);
//         if(Da_Label)
//         {
//             char buf[16];
//             snprintf(buf, sizeof(buf), "%.0f", value);
//             lv_label_set_text(Da_Label, buf);
//         }
//     }
// }

// static void Add_Key_Event_cb(lv_event_t * e)
// {
//     lv_event_code_t code = lv_event_get_code(e);
//     if(code == LV_EVENT_CLICKED || code == LV_EVENT_PRESSING)
//     {
//         value += 1;
//         if(value > 220)
//         {
//             value = 220;
//         }
//         Updata_Dashboard_Value(value);
//     }
// }

// void Car_Dashboard_Gui(lv_style_t * style)
// {
//     //1、创建仪表盘圆
//     Da = lv_meter_create(lv_scr_act());
//     lv_obj_set_size(Da, 500, 500);
//     lv_obj_center(Da);

//     //2、创建仪表盘刻度
//     scale = lv_meter_add_scale(Da);
//     //小刻度
//     lv_meter_set_scale_ticks(Da, scale, 31, 1, 5, lv_color_hex(0x000000));
//     //主刻度
//     lv_meter_set_scale_major_ticks(Da, scale, 2, 4, 15, lv_color_hex(0xff0000), 20);
//     //刻度值和角度范围
//     lv_meter_set_scale_range(Da, scale, 0, 220, 270, 135);

//     //3、创建仪表盘指针
//     indic = lv_meter_add_needle_line(Da, scale, 18, lv_color_hex(0x00ff00), -50);
//     lv_meter_set_indicator_value(Da, indic, (int32_t)value);

//     //4、创建仪表盘标签
//     Da_Label = lv_label_create(Da);
//     char buf[16];
//     snprintf(buf, sizeof(buf), "%.0f", value);
//     lv_label_set_text(Da_Label, buf);
//     lv_obj_set_style_text_font(Da_Label, &lv_font_montserrat_32, NULL);
//     lv_obj_align(Da_Label, LV_ALIGN_CENTER, 0, 100);

//     //5、创建仪表盘控制按钮
//     Add_btn = lv_btn_create(lv_scr_act());
//     lv_obj_set_size(Add_btn, 100, 100);
//     lv_obj_set_style_bg_color(Add_btn, lv_color_hex(0x00ff00), NULL);
//     lv_obj_align(Add_btn, LV_ALIGN_BOTTOM_LEFT, 200, -20);
//     Add_btn_label = lv_label_create(Add_btn);
//     lv_label_set_text(Add_btn_label, "+");
//     lv_obj_set_style_text_font(Add_btn_label, &lv_font_montserrat_48, NULL);
//     lv_obj_set_style_text_color(Add_btn_label, lv_color_hex(0xffffff), NULL);
//     lv_obj_center(Add_btn_label);

//     lv_obj_add_event_cb(Add_btn, Add_Key_Event_cb, LV_EVENT_ALL, NULL);

// }
#include "Car_Dashboard.h"
#include "img_photo.h"

// LED控制宏定义（如果MK_macro.h中没有定义）
#ifndef LED1
#define LED1  0
#endif
#ifndef LED2
#define LED2  1
#endif
#ifndef LED_ON
#define LED_ON  1
#endif
#ifndef LED_OFF
#define LED_OFF 0
#endif

// 全局变量定义
lv_obj_t * Speed_Da = NULL;
lv_obj_t * Speed_Label = NULL;
lv_meter_indicator_t * Speed_indic = NULL;
lv_meter_scale_t * Speed_scale = NULL;

lv_obj_t * RPM_Da = NULL;
lv_obj_t * RPM_Label = NULL;
lv_meter_indicator_t * RPM_indic = NULL;
lv_meter_scale_t * RPM_scale = NULL;

lv_obj_t * Left_Turn_LED = NULL;
lv_obj_t * Right_Turn_LED = NULL;

lv_obj_t * Speed_Add_btn = NULL;
lv_obj_t * Speed_Sub_btn = NULL;
lv_obj_t * Left_Turn_btn = NULL;
lv_obj_t * Right_Turn_btn = NULL;

lv_obj_t * car_icon = NULL;
lv_obj_t * bg_img = NULL;

float speed_value = 0;
float rpm_value = 0;
bool left_turn_on = false;
bool right_turn_on = false;

// 转向灯闪烁定时器
lv_timer_t * turn_blink_timer = NULL;

// 更新车速表
void Update_Speed_Value(float value)
{
    if(Speed_Da && Speed_indic)
    {
        if(value < 0) value = 0;
        if(value > 220) value = 220;
        
        speed_value = value;
        lv_meter_set_indicator_value(Speed_Da, Speed_indic, (int32_t)value);
        
        if(Speed_Label)
        {
            char buf[32];
            snprintf(buf, sizeof(buf), "%.0f", value);
            lv_label_set_text(Speed_Label, buf);
        }
        
        // 根据车速自动调整转速（简单模拟）
        rpm_value = (value / 220.0f) * 8000.0f;   // 220 km/h -> 8000 rpm
        if(rpm_value > 8000) rpm_value = 8000;
        Update_RPM_Value(rpm_value);
    }
}

// 更新转速表
void Update_RPM_Value(float value)
{
    if(RPM_Da && RPM_indic)
    {
        if(value < 0) value = 0;
        if(value > 8000) value = 8000;
        
        rpm_value = value;
        lv_meter_set_indicator_value(RPM_Da, RPM_indic, (int32_t)value);
        
        if(RPM_Label)
        {
            char buf[32];
            snprintf(buf, sizeof(buf), "%.0f", value);
            lv_label_set_text(RPM_Label, buf);
        }
    }
}

// 转向灯闪烁回调
static void turn_blink_cb(lv_timer_t * timer)
{
    if(left_turn_on && Left_Turn_LED)
    {
        lv_opa_t opa = lv_obj_get_style_opa(Left_Turn_LED, LV_PART_MAIN);
        lv_obj_set_style_opa(Left_Turn_LED, opa == 255 ? 80 : 255, LV_PART_MAIN);
    }
    
    if(right_turn_on && Right_Turn_LED)
    {
        lv_opa_t opa = lv_obj_get_style_opa(Right_Turn_LED, LV_PART_MAIN);
        lv_obj_set_style_opa(Right_Turn_LED, opa == 255 ? 80 : 255, LV_PART_MAIN);
    }
}

// 切换左转向灯
void Toggle_Left_Turn(void)
{
    left_turn_on = !left_turn_on;
    
    // 控制硬件LED1 (id=0或LED1宏)
    if(left_turn_on)
    {
        led_ctrl((s32)LED1, (s32)LED_ON);  // 打开LED1
    }
    else
    {
        led_ctrl((s32)LED1, (s32)LED_OFF);  // 关闭LED1
    }
    
    // 更新GUI显示
    if(Left_Turn_LED)
    {
        if(left_turn_on)
        {
            lv_obj_set_style_bg_color(Left_Turn_LED, lv_color_hex(0x00ff00), LV_PART_MAIN);
            lv_obj_set_style_opa(Left_Turn_LED, 255, LV_PART_MAIN);
        }
        else
        {
            lv_obj_set_style_bg_color(Left_Turn_LED, lv_color_hex(0x404040), LV_PART_MAIN);
            lv_obj_set_style_opa(Left_Turn_LED, 255, LV_PART_MAIN);
        }
    }
}

// 切换右转向灯
void Toggle_Right_Turn(void)
{
    right_turn_on = !right_turn_on;
    
    // 控制硬件LED2 (id=1或LED2宏)
    if(right_turn_on)
    {
        led_ctrl((s32)LED2, (s32)LED_ON);  // 打开LED2
    }
    else
    {
        led_ctrl((s32)LED2, (s32)LED_OFF);  // 关闭LED2
    }
    
    // 更新GUI显示
    if(Right_Turn_LED)
    {
        if(right_turn_on)
        {
            lv_obj_set_style_bg_color(Right_Turn_LED, lv_color_hex(0x00ff00), LV_PART_MAIN);
            lv_obj_set_style_opa(Right_Turn_LED, 255, LV_PART_MAIN);
        }
        else
        {
            lv_obj_set_style_bg_color(Right_Turn_LED, lv_color_hex(0x404040), LV_PART_MAIN);
            lv_obj_set_style_opa(Right_Turn_LED, 255, LV_PART_MAIN);
        }
    }
}

// 加速按钮回调
static void Speed_Add_Event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED || code == LV_EVENT_PRESSING)
    {
        speed_value += 2;
        if(speed_value > 220) speed_value = 220;
        Update_Speed_Value(speed_value);
    }
}

// 减速按钮回调
static void Speed_Sub_Event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED || code == LV_EVENT_PRESSING)
    {
        speed_value -= 2;
        if(speed_value < 0) speed_value = 0;
        Update_Speed_Value(speed_value);
    }
}

// 左转向按钮回调
static void Left_Turn_Event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED)
    {
        Toggle_Left_Turn();
    }
}

// 右转向按钮回调
static void Right_Turn_Event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED)
    {
        Toggle_Right_Turn();
    }
}

// 主界面创建函数
void Car_Dashboard_Gui(void)
{
    
    // 方法1：加载文件系统中的图片（PNG/JPG）
    lv_obj_t * png_img = lv_img_create(lv_scr_act());
    // 2.设置图片
    lv_img_set_src(png_img, "A:1.png");
    // 3.设置图片位置
    lv_obj_center(png_img);

    // ========== 2. 创建车速表（左侧）==========
    Speed_Da = lv_meter_create(lv_scr_act());
    lv_obj_set_size(Speed_Da, 350, 350);
    lv_obj_align(Speed_Da, LV_ALIGN_LEFT_MID, 50, -20);
    
    // 车速表样式
    lv_obj_set_style_bg_color(Speed_Da, lv_color_hex(0x1a1a1a), LV_PART_MAIN);
    lv_obj_set_style_border_color(Speed_Da, lv_color_hex(0x00ffff), LV_PART_MAIN);
    lv_obj_set_style_border_width(Speed_Da, 6, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(Speed_Da, 40, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(Speed_Da, lv_color_hex(0x00ffff), LV_PART_MAIN);
    lv_obj_set_style_text_color(Speed_Da, lv_color_hex(0xffffff), LV_PART_TICKS);
    
    // 车速表刻度（0-220 km/h）
    Speed_scale = lv_meter_add_scale(Speed_Da);
    lv_meter_set_scale_ticks(Speed_Da, Speed_scale, 23, 2, 8, lv_color_hex(0x00ffff));
    lv_meter_set_scale_major_ticks(Speed_Da, Speed_scale, 2, 4, 18, lv_color_hex(0xff9900), 22);
    lv_meter_set_scale_range(Speed_Da, Speed_scale, 0, 220, 270, 135);
    
    // 车速指针
    Speed_indic = lv_meter_add_needle_line(Speed_Da, Speed_scale, 18, lv_color_hex(0xff0000), -50);
    
    // 车速数字显示
    Speed_Label = lv_label_create(Speed_Da);
    lv_label_set_text(Speed_Label, "0");
    lv_obj_set_style_text_font(Speed_Label, &lv_font_montserrat_38, LV_PART_MAIN);
    lv_obj_set_style_text_color(Speed_Label, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_align(Speed_Label, LV_ALIGN_CENTER, 0, 80);
    lv_obj_set_style_shadow_width(Speed_Label, 25, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(Speed_Label, lv_color_hex(0x00ffff), LV_PART_MAIN);
    
    // 车速单位
    lv_obj_t * speed_unit = lv_label_create(Speed_Da);
    lv_label_set_text(speed_unit, "km/h");
    lv_obj_set_style_text_font(speed_unit, &lv_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_style_text_color(speed_unit, lv_color_hex(0x00ffff), LV_PART_MAIN);
    lv_obj_align(speed_unit, LV_ALIGN_CENTER, 0, 115);

    // ========== 3. 创建转速表（右侧）==========
    RPM_Da = lv_meter_create(lv_scr_act());
    lv_obj_set_size(RPM_Da, 350, 350);
    lv_obj_align(RPM_Da, LV_ALIGN_RIGHT_MID, -50, -20);
    
    // 转速表样式
    lv_obj_set_style_bg_color(RPM_Da, lv_color_hex(0x1a1a1a), LV_PART_MAIN);
    lv_obj_set_style_border_color(RPM_Da, lv_color_hex(0xff00ff), LV_PART_MAIN);
    lv_obj_set_style_border_width(RPM_Da, 6, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(RPM_Da, 40, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(RPM_Da, lv_color_hex(0xff00ff), LV_PART_MAIN);
    lv_obj_set_style_text_color(RPM_Da, lv_color_hex(0xffffff), LV_PART_TICKS);
    
    // 转速表刻度（0-8 x1000 RPM）
    RPM_scale = lv_meter_add_scale(RPM_Da);
    lv_meter_set_scale_ticks(RPM_Da, RPM_scale, 81, 2, 8, lv_color_hex(0xff00ff));
    lv_meter_set_scale_major_ticks(RPM_Da, RPM_scale, 10, 4, 18, lv_color_hex(0xff9900), 9);
    lv_meter_set_scale_range(RPM_Da, RPM_scale, 0, 8000, 270, 135);
    
    // 转速指针
    RPM_indic = lv_meter_add_needle_line(RPM_Da, RPM_scale, 18, lv_color_hex(0xff0000), -50);
    
    // 转速数字显示
    RPM_Label = lv_label_create(RPM_Da);
    lv_label_set_text(RPM_Label, "0");
    lv_obj_set_style_text_font(RPM_Label, &lv_font_montserrat_32, LV_PART_MAIN);
    lv_obj_set_style_text_color(RPM_Label, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_align(RPM_Label, LV_ALIGN_CENTER, 0, 80);
    lv_obj_set_style_shadow_width(RPM_Label, 25, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(RPM_Label, lv_color_hex(0xff00ff), LV_PART_MAIN);
    
    // 转速单位
    lv_obj_t * rpm_unit = lv_label_create(RPM_Da);
    lv_label_set_text(rpm_unit, "RPM");
    lv_obj_set_style_text_font(rpm_unit, &lv_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_style_text_color(rpm_unit, lv_color_hex(0xff00ff), LV_PART_MAIN);
    lv_obj_align(rpm_unit, LV_ALIGN_CENTER, 0, 115);

    // ========== 4. 创建中间车辆图标区域 ==========
    car_icon = lv_obj_create(lv_scr_act());
    lv_obj_set_size(car_icon, 120, 180);
    lv_obj_center(car_icon);
    lv_obj_set_style_bg_color(car_icon, lv_color_hex(0x2a2a2a), LV_PART_MAIN);
    lv_obj_set_style_border_width(car_icon, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(car_icon, 15, LV_PART_MAIN);
    

    // 简单的车辆图标文字
    lv_obj_t * car_label = lv_label_create(car_icon);
    lv_label_set_text(car_label, LV_SYMBOL_GPS);
    lv_obj_set_style_text_font(car_label, &lv_font_montserrat_48, LV_PART_MAIN);
    lv_obj_set_style_text_color(car_label, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_center(car_label);

    // ========== 5. 创建左转向LED指示灯 ==========
    Left_Turn_LED = lv_obj_create(lv_scr_act());
    lv_obj_set_size(Left_Turn_LED, 60, 30);
    lv_obj_align(Left_Turn_LED, LV_ALIGN_TOP_MID, -80, 30);
    lv_obj_set_style_bg_color(Left_Turn_LED, lv_color_hex(0x404040), LV_PART_MAIN);
    lv_obj_set_style_border_width(Left_Turn_LED, 3, LV_PART_MAIN);
    lv_obj_set_style_border_color(Left_Turn_LED, lv_color_hex(0x00ff00), LV_PART_MAIN);
    lv_obj_set_style_radius(Left_Turn_LED, 8, LV_PART_MAIN);
    
    lv_obj_t * left_arrow = lv_label_create(Left_Turn_LED);
    lv_label_set_text(left_arrow, LV_SYMBOL_LEFT);
    lv_obj_set_style_text_color(left_arrow, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_center(left_arrow);

    // ========== 6. 创建右转向LED指示灯 ==========
    Right_Turn_LED = lv_obj_create(lv_scr_act());
    lv_obj_set_size(Right_Turn_LED, 60, 30);
    lv_obj_align(Right_Turn_LED, LV_ALIGN_TOP_MID, 80, 30);
    lv_obj_set_style_bg_color(Right_Turn_LED, lv_color_hex(0x404040), LV_PART_MAIN);
    lv_obj_set_style_border_width(Right_Turn_LED, 3, LV_PART_MAIN);
    lv_obj_set_style_border_color(Right_Turn_LED, lv_color_hex(0x00ff00), LV_PART_MAIN);
    lv_obj_set_style_radius(Right_Turn_LED, 8, LV_PART_MAIN);
    
    lv_obj_t * right_arrow = lv_label_create(Right_Turn_LED);
    lv_label_set_text(right_arrow, LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(right_arrow, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_center(right_arrow);

    // ========== 7. 创建加速按钮 ==========
    Speed_Add_btn = lv_btn_create(lv_scr_act());
    lv_obj_set_size(Speed_Add_btn, 100, 100);
    lv_obj_align(Speed_Add_btn, LV_ALIGN_BOTTOM_RIGHT, -50, -30);
    
    lv_obj_set_style_bg_color(Speed_Add_btn, lv_color_hex(0x00ff00), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_color(Speed_Add_btn, lv_color_hex(0x00cc00), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_dir(Speed_Add_btn, LV_GRAD_DIR_VER, LV_PART_MAIN);
    lv_obj_set_style_radius(Speed_Add_btn, 25, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(Speed_Add_btn, 30, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(Speed_Add_btn, lv_color_hex(0x00ff00), LV_PART_MAIN);
    
    lv_obj_t * add_label = lv_label_create(Speed_Add_btn);
    lv_label_set_text(add_label, "+");
    lv_obj_set_style_text_font(add_label, &lv_font_montserrat_42, LV_PART_MAIN);
    lv_obj_set_style_text_color(add_label, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_center(add_label);
    
    lv_obj_add_event_cb(Speed_Add_btn, Speed_Add_Event_cb, LV_EVENT_ALL, NULL);

    // ========== 8. 创建减速按钮 ==========
    Speed_Sub_btn = lv_btn_create(lv_scr_act());
    lv_obj_set_size(Speed_Sub_btn, 100, 100);
    lv_obj_align(Speed_Sub_btn, LV_ALIGN_BOTTOM_LEFT, 50, -30);
    
    lv_obj_set_style_bg_color(Speed_Sub_btn, lv_color_hex(0xff00ff), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_color(Speed_Sub_btn, lv_color_hex(0xcc00cc), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_dir(Speed_Sub_btn, LV_GRAD_DIR_VER, LV_PART_MAIN);
    lv_obj_set_style_radius(Speed_Sub_btn, 25, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(Speed_Sub_btn, 30, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(Speed_Sub_btn, lv_color_hex(0xff00ff), LV_PART_MAIN);
    
    lv_obj_t * sub_label = lv_label_create(Speed_Sub_btn);
    lv_label_set_text(sub_label, "-");
    lv_obj_set_style_text_font(sub_label, &lv_font_montserrat_42, LV_PART_MAIN);
    lv_obj_set_style_text_color(sub_label, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_center(sub_label);
    
    lv_obj_add_event_cb(Speed_Sub_btn, Speed_Sub_Event_cb, LV_EVENT_ALL, NULL);

    // ========== 9. 创建左转向按钮 ==========
    Left_Turn_btn = lv_btn_create(lv_scr_act());
    lv_obj_set_size(Left_Turn_btn, 80, 60);
    lv_obj_align(Left_Turn_btn, LV_ALIGN_BOTTOM_LEFT, 50, -150);
    
    lv_obj_set_style_bg_color(Left_Turn_btn, lv_color_hex(0x3a3a3a), LV_PART_MAIN);
    lv_obj_set_style_radius(Left_Turn_btn, 15, LV_PART_MAIN);
    
    lv_obj_t * left_btn_label = lv_label_create(Left_Turn_btn);
    lv_label_set_text(left_btn_label, LV_SYMBOL_LEFT " L");
    lv_obj_set_style_text_color(left_btn_label, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_center(left_btn_label);
    
    lv_obj_add_event_cb(Left_Turn_btn, Left_Turn_Event_cb, LV_EVENT_ALL, NULL);

    // ========== 10. 创建右转向按钮 ==========
    Right_Turn_btn = lv_btn_create(lv_scr_act());
    lv_obj_set_size(Right_Turn_btn, 80, 60);
    lv_obj_align(Right_Turn_btn, LV_ALIGN_BOTTOM_RIGHT, -50, -150);
    
    lv_obj_set_style_bg_color(Right_Turn_btn, lv_color_hex(0x3a3a3a), LV_PART_MAIN);
    lv_obj_set_style_radius(Right_Turn_btn, 15, LV_PART_MAIN);
    
    lv_obj_t * right_btn_label = lv_label_create(Right_Turn_btn);
    lv_label_set_text(right_btn_label, "R " LV_SYMBOL_RIGHT);
    lv_obj_set_style_text_color(right_btn_label, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_center(right_btn_label);
    
    lv_obj_add_event_cb(Right_Turn_btn, Right_Turn_Event_cb, LV_EVENT_ALL, NULL);

    // ========== 11. 创建转向灯闪烁定时器 ==========
    turn_blink_timer = lv_timer_create(turn_blink_cb, 500, NULL);
    
    // 初始化数值
    Update_Speed_Value(0);
    Update_RPM_Value(0);
}