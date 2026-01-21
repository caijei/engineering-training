#include "Settings_Mode.h"
#include <stdio.h>

static lv_obj_t * settings_cont   = NULL;
static lv_obj_t * label_vol_val   = NULL;
static lv_obj_t * label_light_val = NULL;

// 退出回调
static void Exit_Settings_Handler(lv_event_t * e)
{
    if(lv_event_get_code(e) == LV_EVENT_CLICKED) {
        if(settings_cont) {
            lv_obj_del(settings_cont);
            settings_cont = NULL;
        }
        if(dashboard_screen) {
            lv_scr_load(dashboard_screen);
        }
    }
}

// 音量滑块回调
static void Volume_Slider_Handler(lv_event_t * e)
{
    lv_obj_t * slider = lv_event_get_target(e);
    int val           = (int)lv_slider_get_value(slider);

    // 更新百分比显示
    lv_label_set_text_fmt(label_vol_val, "%d%%", val);

    // 实际应用：调用系统命令调节音量 (示例：amixer)
    // char cmd[64];
    // snprintf(cmd, sizeof(cmd), "amixer set Master %d%%", val);
    // system(cmd);
}

// 亮度滑块回调
static void Light_Slider_Handler(lv_event_t * e)
{
    lv_obj_t * slider = lv_event_get_target(e);
    int val           = (int)lv_slider_get_value(slider);

    lv_label_set_text_fmt(label_light_val, "%d%%", val);

    // 实际应用：写 PWM 文件
    // char cmd[64];
    // snprintf(cmd, sizeof(cmd), "echo %d > /sys/class/backlight/backlight/brightness", val);
    // system(cmd);
}

// 主题开关回调
static void Theme_Switch_Handler(lv_event_t * e)
{
    lv_obj_t * sw = lv_event_get_target(e);
    if(lv_obj_has_state(sw, LV_STATE_CHECKED)) {
        // 夜间模式 (简单演示：把背景变深)
        lv_obj_set_style_bg_color(settings_cont, lv_color_hex(0x000000), 0);
    } else {
        // 日间模式
        lv_obj_set_style_bg_color(settings_cont, lv_color_hex(0x202020), 0);
    }
}

// 创建通用的设置行 (图标 + 标题 + 右侧控件)
static void create_setting_item(lv_obj_t * parent, const char * icon, const char * title, lv_obj_t * control)
{
    lv_obj_t * cont = lv_obj_create(parent);
    lv_obj_set_size(cont, 900, 80);
    lv_obj_set_style_bg_color(cont, lv_color_hex(0x353535), 0);
    lv_obj_set_style_border_width(cont, 0, 0);
    lv_obj_set_style_radius(cont, 15, 0);
    lv_obj_clear_flag(cont, LV_OBJ_FLAG_SCROLLABLE);

    // 图标
    lv_obj_t * ico = lv_label_create(cont);
    lv_label_set_text(ico, icon);
    lv_obj_set_style_text_font(ico, &lv_font_montserrat_24, 0);
    lv_obj_set_style_text_color(ico, lv_color_hex(0x00BFFF), 0);
    lv_obj_align(ico, LV_ALIGN_LEFT_MID, 10, 0);

    // 标题
    lv_obj_t * lbl = lv_label_create(cont);
    lv_label_set_text(lbl, title);
    // 这里如果传入了中文字体样式可以应用
    // lv_obj_add_style(lbl, my_font_style, 0);
    lv_obj_set_style_text_color(lbl, lv_color_white(), 0);
    lv_obj_set_style_text_font(lbl, &lv_font_montserrat_20, 0); // 暂用英文
    lv_obj_align(lbl, LV_ALIGN_LEFT_MID, 50, 0);

    // 将传入的控件 (滑块/开关) 放在右侧
    if(control) {
        lv_obj_set_parent(control, cont);
        lv_obj_align(control, LV_ALIGN_RIGHT_MID, -20, 0);
    }
}

void Settings_Mode_Gui(lv_style_t * font_style)
{
    // 1. 全屏容器
    settings_cont = lv_obj_create(lv_scr_act());
    lv_obj_set_size(settings_cont, 1024, 600);
    lv_obj_set_style_bg_color(settings_cont, lv_color_hex(0x202020), 0);
    lv_obj_set_style_border_width(settings_cont, 0, 0);
    lv_obj_center(settings_cont);

    // 2. 顶部标题栏
    lv_obj_t * header = lv_obj_create(settings_cont);
    lv_obj_set_size(header, 1024, 80);
    lv_obj_align(header, LV_ALIGN_TOP_MID, 0, 0);
    lv_obj_set_style_bg_color(header, lv_color_hex(0x151515), 0);
    lv_obj_set_style_border_width(header, 0, 0);

    lv_obj_t * title = lv_label_create(header);
    lv_label_set_text(title, "SETTINGS");
    lv_obj_set_style_text_font(title, &lv_font_montserrat_32, 0);
    lv_obj_set_style_text_color(title, lv_color_white(), 0);
    lv_obj_center(title);

    // 返回按钮
    lv_obj_t * btn_back = lv_btn_create(header);
    lv_obj_set_size(btn_back, 100, 50);
    lv_obj_align(btn_back, LV_ALIGN_LEFT_MID, 20, 0);
    lv_obj_set_style_bg_color(btn_back, lv_color_hex(0x404040), 0);
    lv_obj_add_event_cb(btn_back, Exit_Settings_Handler, LV_EVENT_CLICKED, NULL);
    lv_obj_t * lbl_back = lv_label_create(btn_back);
    lv_label_set_text(lbl_back, LV_SYMBOL_LEFT " Back");
    lv_obj_center(lbl_back);

    // 3. 设置列表容器 (Flex布局，垂直排列)
    lv_obj_t * list_cont = lv_obj_create(settings_cont);
    lv_obj_set_size(list_cont, 940, 500);
    lv_obj_align(list_cont, LV_ALIGN_BOTTOM_MID, 0, -10);
    lv_obj_set_style_bg_opa(list_cont, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(list_cont, 0, 0);
    lv_obj_set_flex_flow(list_cont, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(list_cont, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_gap(list_cont, 15, 0);

    // --- 项目 1: 音量调节 ---
    lv_obj_t * slider_vol = lv_slider_create(NULL); // 暂时没有父对象
    lv_obj_set_size(slider_vol, 300, 15);
    lv_slider_set_range(slider_vol, 0, 100);
    lv_slider_set_value(slider_vol, 60, LV_ANIM_OFF);
    lv_obj_add_event_cb(slider_vol, Volume_Slider_Handler, LV_EVENT_VALUE_CHANGED, NULL);

    // 显示数值的标签 (稍微hack一下，把标签放在滑块左边一点，这里简化处理直接在回调里更新)
    label_vol_val = lv_label_create(slider_vol);
    lv_label_set_text(label_vol_val, "60%");
    lv_obj_align(label_vol_val, LV_ALIGN_CENTER, 0, -25);

    create_setting_item(list_cont, LV_SYMBOL_VOLUME_MAX, "System Volume", slider_vol);

    // --- 项目 2: 屏幕亮度 ---
    lv_obj_t * slider_light = lv_slider_create(NULL);
    lv_obj_set_size(slider_light, 300, 15);
    lv_slider_set_range(slider_light, 10, 100);
    lv_slider_set_value(slider_light, 80, LV_ANIM_OFF);
    lv_obj_add_event_cb(slider_light, Light_Slider_Handler, LV_EVENT_VALUE_CHANGED, NULL);

    label_light_val = lv_label_create(slider_light);
    lv_label_set_text(label_light_val, "80%");
    lv_obj_align(label_light_val, LV_ALIGN_CENTER, 0, -25);

    create_setting_item(list_cont, LV_SYMBOL_EYE_OPEN, "Screen Brightness", slider_light);

    // --- 项目 3: 夜间模式开关 ---
    lv_obj_t * sw_theme = lv_switch_create(NULL);
    lv_obj_add_event_cb(sw_theme, Theme_Switch_Handler, LV_EVENT_VALUE_CHANGED, NULL);
    create_setting_item(list_cont, LV_SYMBOL_REFRESH, "Night Mode", sw_theme);

    // --- 项目 4: 系统信息 (只读) ---
    lv_obj_t * info_lbl = lv_label_create(NULL);
    lv_label_set_text(info_lbl, "v1.0.2 (2026-01-21)");
    lv_obj_set_style_text_color(info_lbl, lv_color_hex(0x808080), 0);
    create_setting_item(list_cont, LV_SYMBOL_SETTINGS, "System Version", info_lbl);
}