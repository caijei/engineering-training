#include "User_Lvgl_Dashboard.h"
#include "../Video/User_Lvgl_Video_Mode_Gui.h"
#include "LVGL_Music_Gui.h"
#include "../mode/Car_Dashboard.h"
#include "../mode/img_photo.h"
#include "../mode/Stopwatch_Mode.h"
#include "../mode/Settings_Mode.h"
#include <time.h>
#include <stdio.h>

lv_obj_t * dashboard_screen = NULL;
static lv_style_t style_icon_btn;
static lv_style_t style_text_color;

static void update_time_label(lv_obj_t * label)
{
    time_t rawtime;
    struct tm * timeinfo;
    char buffer[16];
    time(&rawtime);
    timeinfo = localtime(&rawtime);
    strftime(buffer, 16, "%H:%M", timeinfo);
    lv_label_set_text(label, buffer);
}

static void Car_Dashboard_Click_Handler(lv_event_t * e)
{
    Car_Dashboard_Gui();
}

static void Video_App_Click_Handler(lv_event_t * e)
{
    lv_style_t * incoming_style = (lv_style_t *)lv_event_get_user_data(e);
    if(incoming_style != NULL) {
        Video_Mode_Gui(incoming_style);
    }
}

static void Music_App_Click_Handler(lv_event_t * e)
{
    lv_style_t * incoming_style = (lv_style_t *)lv_event_get_user_data(e);
    if(incoming_style != NULL) {
        Music_Mode_Gui(incoming_style);
    }
}
// 图库点击回调
static void Photo_App_Click_Handler(lv_event_t * e)
{
    lv_style_t * incoming_style = (lv_style_t *)lv_event_get_user_data(e);
    Photo_Mode_Gui(incoming_style);
}

// 秒表点击回调
static void Stopwatch_App_Click_Handler(lv_event_t * e)
{
    lv_style_t * incoming_style = (lv_style_t *)lv_event_get_user_data(e);
    Stopwatch_Mode_Gui(incoming_style);
}

// 设置点击回调
static void Settings_App_Click_Handler(lv_event_t * e)
{
    lv_style_t * incoming_style = (lv_style_t *)lv_event_get_user_data(e);
    Settings_Mode_Gui(incoming_style);
}

static void create_app_btn(lv_obj_t * parent, const char * icon_symbol, const char * text, lv_color_t color,
                           lv_event_cb_t cb, lv_style_t * font_style)
{
    // 1. 创建容器
    lv_obj_t * cont = lv_obj_create(parent);
    lv_obj_set_size(cont, 140, 140);
    lv_obj_set_style_bg_opa(cont, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(cont, 0, 0);
    lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(cont, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_gap(cont, 10, 0);

    // 2. 创建圆形按钮
    lv_obj_t * btn = lv_btn_create(cont);
    lv_obj_set_size(btn, 90, 90);
    lv_obj_add_style(btn, &style_icon_btn, 0);
    lv_obj_set_style_bg_color(btn, color, 0);
    if(cb) lv_obj_add_event_cb(btn, cb, LV_EVENT_CLICKED, font_style);

    // 3. 图标
    lv_obj_t * icon = lv_label_create(btn);
    lv_label_set_text(icon, icon_symbol);
    lv_obj_set_style_text_font(icon, &lv_font_montserrat_32, 0);
    lv_obj_center(icon);

    // 4. 文字标签
    lv_obj_t * label = lv_label_create(cont);
    lv_label_set_text(label, text);
    lv_obj_add_style(label, &style_text_color, 0);
    if(font_style != NULL) {
        lv_obj_add_style(label, font_style, 0);
    }
}

void Create_Dashboard_Gui(lv_style_t * font_style)
{
    // 初始化图标样式
    lv_style_init(&style_icon_btn);
    lv_style_set_radius(&style_icon_btn, LV_RADIUS_CIRCLE);
    lv_style_set_shadow_width(&style_icon_btn, 20);
    lv_style_set_shadow_color(&style_icon_btn, lv_color_hex(0x000000));
    lv_style_set_shadow_opa(&style_icon_btn, LV_OPA_40);

    // 初始化文字颜色样式
    lv_style_init(&style_text_color);
    lv_style_set_text_color(&style_text_color, lv_color_white());

    // 创建屏幕
    if(dashboard_screen == NULL) {
        dashboard_screen = lv_obj_create(NULL);
        lv_obj_set_style_bg_color(dashboard_screen, lv_color_hex(0x101010), 0);
    }
    lv_scr_load(dashboard_screen);

    // 左侧面板
    lv_obj_t * panel_left = lv_obj_create(dashboard_screen);
    lv_obj_set_size(panel_left, 300, 600);
    lv_obj_align(panel_left, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_bg_opa(panel_left, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(panel_left, 0, 0);

    lv_obj_t * time_lbl = lv_label_create(panel_left);
    update_time_label(time_lbl);
    lv_obj_set_style_text_font(time_lbl, &lv_font_montserrat_48, 0);
    lv_obj_set_style_text_color(time_lbl, lv_color_white(), 0);
    lv_obj_align(time_lbl, LV_ALIGN_CENTER, 0, -50);

    lv_obj_t * date_lbl = lv_label_create(panel_left);
    lv_label_set_text(date_lbl, "2026-01-20");
    lv_obj_set_style_text_align(date_lbl, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_text_color(date_lbl, lv_color_hex(0x3498db), 0);
    lv_obj_align(date_lbl, LV_ALIGN_CENTER, 0, 20);

    // 右侧面板
    lv_obj_t * panel_right = lv_obj_create(dashboard_screen);
    lv_obj_set_size(panel_right, 724, 600);
    lv_obj_align(panel_right, LV_ALIGN_RIGHT_MID, 0, 0);
    lv_obj_set_style_bg_opa(panel_right, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(panel_right, 0, 0);
    lv_obj_set_flex_flow(panel_right, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_flex_align(panel_right, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_row(panel_right, 30, 0);
    lv_obj_set_style_pad_column(panel_right, 30, 0);

    // --- 应用列表 ---

    // 1. 仪表盘
    create_app_btn(panel_right, LV_SYMBOL_GPS, "仪表盘", lv_palette_main(LV_PALETTE_ORANGE),
                   Car_Dashboard_Click_Handler, font_style);

    // 2. 音乐
    create_app_btn(panel_right, LV_SYMBOL_AUDIO, "音乐", lv_palette_main(LV_PALETTE_TEAL), Music_App_Click_Handler,
                   font_style);

    // 3. 视频
    create_app_btn(panel_right, LV_SYMBOL_VIDEO, "视频", lv_palette_main(LV_PALETTE_GREEN), Video_App_Click_Handler,
                   font_style);

    // 4. 设置
    create_app_btn(panel_right, LV_SYMBOL_SETTINGS, "设置", lv_palette_main(LV_PALETTE_PURPLE),Settings_App_Click_Handler, font_style);

    // 5.秒表 (使用 EYE_OPEN 宏，需全大写)
    create_app_btn(panel_right, LV_SYMBOL_EYE_OPEN, "秒表", lv_palette_main(LV_PALETTE_INDIGO),Stopwatch_App_Click_Handler, font_style);
    // 图库 (使用 IMAGE 图标)
    create_app_btn(panel_right, LV_SYMBOL_IMAGE, "图库", lv_palette_main(LV_PALETTE_PINK), Photo_App_Click_Handler,font_style);

}