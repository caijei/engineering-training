#include "User_Lvgl_Video_Mode_Gui.h"

// 全局变量
static lv_obj_t *video_container;
static lv_obj_t *status_label;
static lv_obj_t *video_name_label;
static lv_obj_t *play_pause_btn;
static lv_obj_t *play_pause_label;
static bool is_playing = false;
static bool is_paused = false;

// 外部变量声明
extern char *Video_Path[];
extern int Video_Flag;

// 更新视频名称显示
static void Update_Video_Name(void)
{
    char video_info[100];
    snprintf(video_info, sizeof(video_info), "当前视频: %s", Video_Path[Video_Flag]);
    lv_label_set_text(video_name_label, video_info);
}

// 播放/暂停按钮事件处理
static void Play_Button_Event_Handler(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    
    if(code == LV_EVENT_CLICKED) 
    {
        if(!is_playing) 
        {
            // 开始播放
            Play_Video_Mode("/dev/dri/card0", 1024, 600, 0, 0, 1.0, 0);
            lv_label_set_text(play_pause_label, LV_SYMBOL_PAUSE);
            lv_label_set_text(status_label, "状态: 播放中");
            is_playing = true;
            is_paused = false;
        }
        else if(is_paused) 
        {
            // 继续播放
            Continue_Video_Mode();
            lv_label_set_text(play_pause_label, LV_SYMBOL_PAUSE);
            lv_label_set_text(status_label, "状态: 播放中");
            is_paused = false;
        }
        else 
        {
            // 暂停播放
            Stop_Video_Mode();
            lv_label_set_text(play_pause_label, LV_SYMBOL_PLAY);
            lv_label_set_text(status_label, "状态: 已暂停");
            is_paused = true;
        }
    }
}

// 停止按钮事件处理
static void Stop_Button_Event_Handler(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    
    if(code == LV_EVENT_CLICKED) 
    {
        Terminate_Video_Mode();
        lv_label_set_text(play_pause_label, LV_SYMBOL_PLAY);
        lv_label_set_text(status_label, "状态: 已停止");
        is_playing = false;
        is_paused = false;
    }
}

// 上一个视频按钮事件处理
static void Prev_Button_Event_Handler(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    
    if(code == LV_EVENT_CLICKED) 
    {
        if(is_playing) 
        {
            Terminate_Video_Mode();
            Perv_Video_Mode("/dev/dri/card0", 1024, 600, 0, 0);
            lv_label_set_text(status_label, "状态: 播放中");
            is_playing = true;
            is_paused = false;
        }
        else 
        {
            Video_Flag -= 1;
            if(Video_Flag < 0) Video_Flag = 2;
        }
        Update_Video_Name();
    }
}

// 下一个视频按钮事件处理
static void Next_Button_Event_Handler(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    
    if(code == LV_EVENT_CLICKED) 
    {
        if(is_playing) 
        {
            Terminate_Video_Mode();
            Next_Video_Mode("/dev/dri/card0", 1024, 600, 0, 0);
            lv_label_set_text(status_label, "状态: 播放中");
            is_playing = true;
            is_paused = false;
        }
        else 
        {
            Video_Flag += 1;
            if(Video_Flag > 2) Video_Flag = 0;
        }
        Update_Video_Name();
    }
}

// 退出按钮事件处理
static void Exit_Button_Event_Handler(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    
    if(code == LV_EVENT_CLICKED) 
    {
        Terminate_Video_Mode();
        lv_obj_del(video_container);
    }
}

// 创建视频播放GUI
void Video_Mode_Gui(lv_style_t *font_style)
{
    // 创建主容器
    video_container = lv_obj_create(lv_scr_act());
    lv_obj_set_size(video_container, 1024, 600);
    lv_obj_center(video_container);
    lv_obj_set_style_bg_color(video_container, lv_color_hex(0x2C3E50), 0);
    
    // 创建标题
    lv_obj_t *title_label = lv_label_create(video_container);
    lv_obj_add_style(title_label, font_style, 0);
    lv_label_set_text(title_label, "视频播放器");
    lv_obj_align(title_label, LV_ALIGN_TOP_MID, 0, 20);
    lv_obj_set_style_text_color(title_label, lv_color_hex(0xFFFFFF), 0);
    
    // 创建视频名称显示
    video_name_label = lv_label_create(video_container);
    lv_obj_add_style(video_name_label, font_style, 0);
    lv_obj_align(video_name_label, LV_ALIGN_TOP_MID, 0, 80);
    lv_obj_set_style_text_color(video_name_label, lv_color_hex(0xECF0F1), 0);
    Update_Video_Name();
    
    // 创建状态显示
    status_label = lv_label_create(video_container);
    lv_obj_add_style(status_label, font_style, 0);
    lv_label_set_text(status_label, "状态: 就绪");
    lv_obj_align(status_label, LV_ALIGN_TOP_MID, 0, 140);
    lv_obj_set_style_text_color(status_label, lv_color_hex(0x3498DB), 0);
    
    // 按钮样式
    static lv_style_t btn_style;
    lv_style_init(&btn_style);
    lv_style_set_radius(&btn_style, 10);
    lv_style_set_bg_color(&btn_style, lv_color_hex(0x3498DB));
    lv_style_set_border_width(&btn_style, 2);
    lv_style_set_border_color(&btn_style, lv_color_hex(0x2980B9));
    
    // 创建控制按钮容器
    lv_obj_t *btn_container = lv_obj_create(video_container);
    lv_obj_set_size(btn_container, 800, 120);
    lv_obj_align(btn_container, LV_ALIGN_CENTER, 0, 100);
    lv_obj_set_style_bg_opa(btn_container, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(btn_container, 0, 0);
    
    // 上一个按钮
    lv_obj_t *prev_btn = lv_btn_create(btn_container);
    lv_obj_set_size(prev_btn, 120, 80);
    lv_obj_align(prev_btn, LV_ALIGN_LEFT_MID, 50, 0);
    lv_obj_add_style(prev_btn, &btn_style, 0);
    lv_obj_add_event_cb(prev_btn, Prev_Button_Event_Handler, LV_EVENT_CLICKED, NULL);
    
    lv_obj_t *prev_label = lv_label_create(prev_btn);
    lv_label_set_text(prev_label, LV_SYMBOL_PREV);
    lv_obj_center(prev_label);
    lv_obj_set_style_text_font(prev_label, &lv_font_montserrat_32, 0);
    
    // 播放/暂停按钮
    play_pause_btn = lv_btn_create(btn_container);
    lv_obj_set_size(play_pause_btn, 120, 80);
    lv_obj_align(play_pause_btn, LV_ALIGN_LEFT_MID, 200, 0);
    lv_obj_add_style(play_pause_btn, &btn_style, 0);
    lv_obj_add_event_cb(play_pause_btn, Play_Button_Event_Handler, LV_EVENT_CLICKED, NULL);
    
    play_pause_label = lv_label_create(play_pause_btn);
    lv_label_set_text(play_pause_label, LV_SYMBOL_PLAY);
    lv_obj_center(play_pause_label);
    lv_obj_set_style_text_font(play_pause_label, &lv_font_montserrat_32, 0);
    
    // 停止按钮
    lv_obj_t *stop_btn = lv_btn_create(btn_container);
    lv_obj_set_size(stop_btn, 120, 80);
    lv_obj_align(stop_btn, LV_ALIGN_LEFT_MID, 350, 0);
    lv_obj_add_style(stop_btn, &btn_style, 0);
    lv_obj_add_event_cb(stop_btn, Stop_Button_Event_Handler, LV_EVENT_CLICKED, NULL);
    
    lv_obj_t *stop_label = lv_label_create(stop_btn);
    lv_label_set_text(stop_label, LV_SYMBOL_STOP);
    lv_obj_center(stop_label);
    lv_obj_set_style_text_font(stop_label, &lv_font_montserrat_32, 0);
    
    // 下一个按钮
    lv_obj_t *next_btn = lv_btn_create(btn_container);
    lv_obj_set_size(next_btn, 120, 80);
    lv_obj_align(next_btn, LV_ALIGN_LEFT_MID, 500, 0);
    lv_obj_add_style(next_btn, &btn_style, 0);
    lv_obj_add_event_cb(next_btn, Next_Button_Event_Handler, LV_EVENT_CLICKED, NULL);
    
    lv_obj_t *next_label = lv_label_create(next_btn);
    lv_label_set_text(next_label, LV_SYMBOL_NEXT);
    lv_obj_center(next_label);
    lv_obj_set_style_text_font(next_label, &lv_font_montserrat_32, 0);
    
    // 退出按钮
    lv_obj_t *exit_btn = lv_btn_create(video_container);
    lv_obj_set_size(exit_btn, 150, 60);
    lv_obj_align(exit_btn, LV_ALIGN_BOTTOM_MID, 0, -30);
    lv_obj_set_style_bg_color(exit_btn, lv_color_hex(0xE74C3C), 0);
    lv_obj_add_event_cb(exit_btn, Exit_Button_Event_Handler, LV_EVENT_CLICKED, NULL);
    
    lv_obj_t *exit_label = lv_label_create(exit_btn);
    lv_obj_add_style(exit_label, font_style, 0);
    lv_label_set_text(exit_label, "退出");
    lv_obj_center(exit_label);
}