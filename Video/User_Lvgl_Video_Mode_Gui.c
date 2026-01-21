#include "User_Lvgl_Video_Mode_Gui.h"
#include "../mode/User_Lvgl_Dashboard.h"
#include <stdio.h>

// --- 全局对象 ---
static lv_obj_t * video_full_screen  = NULL; // 全屏容器
static lv_obj_t * video_display_area = NULL; // 上半部视频透窗
static lv_obj_t * control_bar        = NULL; // 底部控制栏

static lv_obj_t * label_title     = NULL; // 视频标题
static lv_obj_t * label_status    = NULL; // 状态文字
static lv_obj_t * btn_play        = NULL; // 播放按钮对象(用于切换图标)
static lv_obj_t * label_play_icon = NULL; // 播放按钮上的图标

static bool is_playing = false;
static bool is_paused  = false;

// --- 布局配置 (1024x600屏幕) ---
// 视频高度设为 480，底部保留 120 像素给控制栏
#define VIDEO_X 0
#define VIDEO_Y 0
#define VIDEO_W 1024
#define VIDEO_H 480
#define CTRL_BAR_H (600 - VIDEO_H)

// --- 样式定义 ---
static lv_style_t style_ctrl_bar;
static lv_style_t style_btn_circle; // 普通圆形按钮
static lv_style_t style_btn_play;   // 播放大按钮
static lv_style_t style_text_title; // 标题文字

// 初始化样式
static void init_video_styles(void)
{
    // 1. 控制栏背景：深灰渐变
    lv_style_init(&style_ctrl_bar);
    lv_style_set_bg_color(&style_ctrl_bar, lv_color_hex(0x181818));
    lv_style_set_bg_grad_color(&style_ctrl_bar, lv_color_hex(0x282828));
    lv_style_set_bg_grad_dir(&style_ctrl_bar, LV_GRAD_DIR_VER);
    lv_style_set_border_width(&style_ctrl_bar, 0);
    lv_style_set_shadow_width(&style_ctrl_bar, 20);
    lv_style_set_shadow_color(&style_ctrl_bar, lv_color_hex(0x000000));

    // 2. 普通圆形按钮 (上/下一首，停止)
    lv_style_init(&style_btn_circle);
    lv_style_set_radius(&style_btn_circle, LV_RADIUS_CIRCLE);
    lv_style_set_bg_color(&style_btn_circle, lv_color_hex(0x383838));
    lv_style_set_bg_grad_color(&style_btn_circle, lv_color_hex(0x484848));
    lv_style_set_bg_grad_dir(&style_btn_circle, LV_GRAD_DIR_VER);
    lv_style_set_border_color(&style_btn_circle, lv_color_hex(0x606060));
    lv_style_set_border_width(&style_btn_circle, 2);
    lv_style_set_shadow_width(&style_btn_circle, 10);
    lv_style_set_text_color(&style_btn_circle, lv_color_white());

    // 3. 播放/暂停大按钮 (亮橙色，突出显示)
    lv_style_init(&style_btn_play);
    lv_style_set_radius(&style_btn_play, LV_RADIUS_CIRCLE);
    lv_style_set_bg_color(&style_btn_play, lv_color_hex(0xFF5722)); // 橙色
    lv_style_set_bg_grad_color(&style_btn_play, lv_color_hex(0xFF8A65));
    lv_style_set_bg_grad_dir(&style_btn_play, LV_GRAD_DIR_VER);
    lv_style_set_border_width(&style_btn_play, 0);
    lv_style_set_shadow_width(&style_btn_play, 20);
    lv_style_set_shadow_color(&style_btn_play, lv_color_hex(0xBF360C));
    lv_style_set_text_color(&style_btn_play, lv_color_white());

    // 4. 文字样式
    lv_style_init(&style_text_title);
    lv_style_set_text_color(&style_text_title, lv_color_hex(0xE0E0E0));
}

// 更新界面信息
static void update_ui_info(const char * status_msg)
{
    if(label_title) {
        lv_label_set_text(label_title, Video_Path[Video_Flag]);
    }
    if(label_status) {
        lv_label_set_text(label_status, status_msg);
    }
}

// --- 事件回调 ---

static void Play_Btn_Handler(lv_event_t * e)
{
    if(lv_event_get_code(e) == LV_EVENT_CLICKED) {
        if(!is_playing) {
            // 开始播放
            Play_Video_Mode("/dev/dri/card0", VIDEO_W, VIDEO_H, VIDEO_X, VIDEO_Y, 1.0);
            is_playing = true;
            is_paused  = false;
            lv_label_set_text(label_play_icon, LV_SYMBOL_PAUSE);
            update_ui_info("Playing");
        } else if(!is_paused) {
            // 暂停
            Stop_Video_Mode();
            is_paused = true;
            lv_label_set_text(label_play_icon, LV_SYMBOL_PLAY);
            update_ui_info("Paused");
        } else {
            // 继续
            Continue_Video_Mode();
            is_paused = false;
            lv_label_set_text(label_play_icon, LV_SYMBOL_PAUSE);
            update_ui_info("Playing");
        }
    }
}

static void Stop_Btn_Handler(lv_event_t * e)
{
    if(lv_event_get_code(e) == LV_EVENT_CLICKED) {
        Terminate_Video_Mode();
        is_playing = false;
        is_paused  = false;
        lv_label_set_text(label_play_icon, LV_SYMBOL_PLAY);
        update_ui_info("Stopped");
        // 刷新显示区域以清除残影
        if(video_display_area) lv_obj_invalidate(video_display_area);
    }
}

static void Prev_Btn_Handler(lv_event_t * e)
{
    if(lv_event_get_code(e) == LV_EVENT_CLICKED) {
        if(is_playing) {
            Prev_Video_Mode("/dev/dri/card0", VIDEO_W, VIDEO_H, VIDEO_X, VIDEO_Y);
            is_paused = false;
            lv_label_set_text(label_play_icon, LV_SYMBOL_PAUSE);
            update_ui_info("Playing");
        } else {
            Video_Flag--;
            if(Video_Flag < 0) Video_Flag = 2;
            update_ui_info("Ready");
        }
    }
}

static void Next_Btn_Handler(lv_event_t * e)
{
    if(lv_event_get_code(e) == LV_EVENT_CLICKED) {
        if(is_playing) {
            Next_Video_Mode("/dev/dri/card0", VIDEO_W, VIDEO_H, VIDEO_X, VIDEO_Y);
            is_paused = false;
            lv_label_set_text(label_play_icon, LV_SYMBOL_PAUSE);
            update_ui_info("Playing");
        } else {
            Video_Flag++;
            if(Video_Flag > 2) Video_Flag = 0;
            update_ui_info("Ready");
        }
    }
}

static void Exit_Btn_Handler(lv_event_t * e)
{
    if(lv_event_get_code(e) == LV_EVENT_CLICKED) {
        Terminate_Video_Mode();
        is_playing = false;
        is_paused  = false;

        if(video_full_screen) {
            lv_obj_del(video_full_screen);
            video_full_screen = NULL;
        }
        if(dashboard_screen) {
            lv_scr_load(dashboard_screen);
        }
    }
}

// --- GUI 创建入口 ---
void Video_Mode_Gui(lv_style_t * font_style)
{
    init_video_styles();

    // 1. 全屏主容器
    video_full_screen = lv_obj_create(lv_scr_act());
    lv_obj_set_size(video_full_screen, 1024, 600);
    lv_obj_set_style_bg_color(video_full_screen, lv_color_hex(0x000000), 0);
    lv_obj_set_style_border_width(video_full_screen, 0, 0);
    lv_obj_center(video_full_screen);

    // 2. 视频透窗区域 (Top) - 纯黑/透明，无边框
    video_display_area = lv_obj_create(video_full_screen);
    lv_obj_set_size(video_display_area, VIDEO_W, VIDEO_H);
    lv_obj_align(video_display_area, LV_ALIGN_TOP_MID, 0, 0);
    lv_obj_set_style_bg_color(video_display_area, lv_color_hex(0x000000), 0);
    lv_obj_set_style_border_width(video_display_area, 0, 0);
    lv_obj_set_style_radius(video_display_area, 0, 0);

    // 3. 底部控制栏 (Bottom)
    control_bar = lv_obj_create(video_full_screen);
    lv_obj_set_size(control_bar, 1024, CTRL_BAR_H);
    lv_obj_align(control_bar, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_add_style(control_bar, &style_ctrl_bar, 0);

    // --- 界面元素布局 ---

    // 4. 视频标题 (左上角)
    label_title = lv_label_create(control_bar);
    lv_label_set_long_mode(label_title, LV_LABEL_LONG_SCROLL_CIRCULAR);
    lv_obj_set_width(label_title, 300);
    if(font_style) lv_obj_add_style(label_title, font_style, 0);
    lv_obj_add_style(label_title, &style_text_title, 0);
    lv_obj_align(label_title, LV_ALIGN_TOP_LEFT, 30, 20);

    // 5. 状态文字 (标题下方)
    label_status = lv_label_create(control_bar);
    lv_label_set_text(label_status, "Ready");
    lv_obj_set_style_text_font(label_status, &lv_font_montserrat_20, 0);
    lv_obj_set_style_text_color(label_status, lv_color_hex(0x888888), 0);
    lv_obj_align(label_status, LV_ALIGN_TOP_LEFT, 30, 60);

    // --- 按钮群 (居中) ---

    // 6. 播放/暂停 (C位，最大)
    btn_play = lv_btn_create(control_bar);
    lv_obj_set_size(btn_play, 90, 90);
    lv_obj_align(btn_play, LV_ALIGN_CENTER, 0, -10); // 稍微往上提一点，甚至可以突破边界
    lv_obj_add_style(btn_play, &style_btn_play, 0);
    lv_obj_add_event_cb(btn_play, Play_Btn_Handler, LV_EVENT_CLICKED, NULL);

    label_play_icon = lv_label_create(btn_play);
    lv_label_set_text(label_play_icon, LV_SYMBOL_PLAY);
    lv_obj_set_style_text_font(label_play_icon, &lv_font_montserrat_48, 0); // 大图标
    lv_obj_center(label_play_icon);

    // 7. 上一首 (播放键左侧)
    lv_obj_t * btn_prev = lv_btn_create(control_bar);
    lv_obj_set_size(btn_prev, 60, 60);
    lv_obj_align_to(btn_prev, btn_play, LV_ALIGN_OUT_LEFT_MID, -40, 0);
    lv_obj_add_style(btn_prev, &style_btn_circle, 0);
    lv_obj_add_event_cb(btn_prev, Prev_Btn_Handler, LV_EVENT_CLICKED, NULL);

    lv_obj_t * icon_prev = lv_label_create(btn_prev);
    lv_label_set_text(icon_prev, LV_SYMBOL_PREV);
    lv_obj_set_style_text_font(icon_prev, &lv_font_montserrat_24, 0);
    lv_obj_center(icon_prev);

    // 8. 下一首 (播放键右侧)
    lv_obj_t * btn_next = lv_btn_create(control_bar);
    lv_obj_set_size(btn_next, 60, 60);
    lv_obj_align_to(btn_next, btn_play, LV_ALIGN_OUT_RIGHT_MID, 40, 0);
    lv_obj_add_style(btn_next, &style_btn_circle, 0);
    lv_obj_add_event_cb(btn_next, Next_Btn_Handler, LV_EVENT_CLICKED, NULL);

    lv_obj_t * icon_next = lv_label_create(btn_next);
    lv_label_set_text(icon_next, LV_SYMBOL_NEXT);
    lv_obj_set_style_text_font(icon_next, &lv_font_montserrat_24, 0);
    lv_obj_center(icon_next);

    // 9. 停止 (最左侧)
    lv_obj_t * btn_stop = lv_btn_create(control_bar);
    lv_obj_set_size(btn_stop, 50, 50);
    lv_obj_align_to(btn_stop, btn_prev, LV_ALIGN_OUT_LEFT_MID, -40, 0); // 接着上一首往左排
    lv_obj_add_style(btn_stop, &style_btn_circle, 0);
    lv_obj_set_style_bg_color(btn_stop, lv_color_hex(0x502020), 0); // 微红
    lv_obj_add_event_cb(btn_stop, Stop_Btn_Handler, LV_EVENT_CLICKED, NULL);

    lv_obj_t * icon_stop = lv_label_create(btn_stop);
    lv_label_set_text(icon_stop, LV_SYMBOL_STOP);
    lv_obj_center(icon_stop);

    // 10. 退出/列表 (最右侧，这里用作退出)
    lv_obj_t * btn_exit = lv_btn_create(control_bar);
    lv_obj_set_size(btn_exit, 50, 50);
    lv_obj_align(btn_exit, LV_ALIGN_RIGHT_MID, -40, 0); // 靠屏幕右边缘
    lv_obj_add_style(btn_exit, &style_btn_circle, 0);
    lv_obj_set_style_bg_color(btn_exit, lv_color_hex(0x404040), 0);
    lv_obj_add_event_cb(btn_exit, Exit_Btn_Handler, LV_EVENT_CLICKED, NULL);

    lv_obj_t * icon_exit = lv_label_create(btn_exit);
    lv_label_set_text(icon_exit, LV_SYMBOL_CLOSE); // 使用 X 图标
    lv_obj_center(icon_exit);

    // 初始化显示
    update_ui_info("Ready");
}