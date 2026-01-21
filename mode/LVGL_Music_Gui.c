#include "LVGL_Music_Gui.h"
#include "Music_Mode.h"
#include "../mode/User_Lvgl_Dashboard.h" // 【修改1】引入桌面头文件
#include <stdbool.h>

bool Play_Or_Terminate_Status = false;

// 定义一个总容器，方便退出时一次性删除
static lv_obj_t * music_ui_container = NULL;

lv_obj_t * Music_Name_Lab = NULL;
lv_obj_t * Music_Play_Btn = NULL;
lv_obj_t * Music_Prev_Btn = NULL;
lv_obj_t * Music_Next_Btn = NULL;

// 辅助函数：更新界面上的歌名
static void Update_Music_UI(void)
{
    if(Music_Name_Lab && lv_obj_is_valid(Music_Name_Lab)) {
        char buf[256];
        snprintf(buf, sizeof(buf), "%s", Music_Name[Music_Flag]);
        lv_label_set_text(Music_Name_Lab, buf);
    }
}

// 【修改2】退出按钮回调
static void Exit_Button_Handler(lv_event_t * e)
{
    if(lv_event_get_code(e) == LV_EVENT_CLICKED) {
        // 1. 停止播放 (非常重要，否则回到桌面还在响)
        Terminate_Music_Mode();
        Play_Or_Terminate_Status = false; // 重置状态

        // 2. 删除整个音乐界面容器
        if(music_ui_container != NULL) {
            lv_obj_del(music_ui_container);
            music_ui_container = NULL;
            Music_Name_Lab     = NULL; // 防止野指针
        }

        // 3. 切回主界面
        if(dashboard_screen != NULL) {
            lv_scr_load(dashboard_screen);
        }
    }
}

// 播放/暂停 按钮回调
static void Music_Play_Btn_Key(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED) {
        Play_Or_Terminate_Status = !Play_Or_Terminate_Status;
        if(Play_Or_Terminate_Status) {
            lv_obj_set_style_bg_img_src(Music_Play_Btn, "A:play_On.png", 0);
            Play_Music_Mode();
        } else {
            lv_obj_set_style_bg_img_src(Music_Play_Btn, "A:play_Off.png", 0);
            Terminate_Music_Mode();
        }
    }
}

// 上一首 按钮回调
static void Music_Prev_Btn_Key(lv_event_t * e)
{
    if(lv_event_get_code(e) == LV_EVENT_CLICKED) {
        Prev_Music_Mode();
        Update_Music_UI();
        Play_Or_Terminate_Status = true;
        lv_obj_set_style_bg_img_src(Music_Play_Btn, "A:play_Off.png", 0);
    }
}

// 下一首 按钮回调
static void Music_Next_Btn_Key(lv_event_t * e)
{
    if(lv_event_get_code(e) == LV_EVENT_CLICKED) {
        Next_Music_Mode();
        Update_Music_UI();
        Play_Or_Terminate_Status = true;
        lv_obj_set_style_bg_img_src(Music_Play_Btn, "A:play_Off.png", 0);
    }
}

void Music_Mode_Gui(lv_style_t * style)
{
    // 【修改3】创建全屏容器 (黑色背景)
    music_ui_container = lv_obj_create(lv_scr_act());                   // 在当前屏幕上创建
    lv_obj_set_size(music_ui_container, 1024, 600);                     // 全屏大小
    lv_obj_set_style_bg_color(music_ui_container, lv_color_white(), 0); // 白色色背景
    lv_obj_set_style_border_width(music_ui_container, 0, 0);            // 无边框
    lv_obj_center(music_ui_container);

    // ================= 0. 退出/返回按钮 (左上角) =================
    lv_obj_t * exit_btn = lv_btn_create(music_ui_container); // 父对象改用 music_ui_container
    lv_obj_set_size(exit_btn, 80, 50);
    lv_obj_align(exit_btn, LV_ALIGN_TOP_LEFT, 20, 20);
    lv_obj_set_style_bg_color(exit_btn, lv_palette_main(LV_PALETTE_GREY), 0);
    lv_obj_add_event_cb(exit_btn, Exit_Button_Handler, LV_EVENT_CLICKED, NULL);

    lv_obj_t * exit_label = lv_label_create(exit_btn);
    lv_label_set_text(exit_label, LV_SYMBOL_HOME " Home"); // 使用 Home 图标
    lv_obj_center(exit_label);

    // ================= 1. 歌名标签 =================
    Music_Name_Lab = lv_label_create(music_ui_container); // 父对象改用 music_ui_container
    lv_label_set_long_mode(Music_Name_Lab, LV_LABEL_LONG_SCROLL_CIRCULAR);
    lv_obj_set_width(Music_Name_Lab, 400);
    lv_obj_set_style_text_align(Music_Name_Lab, LV_TEXT_ALIGN_CENTER, 0);

    if(style) lv_obj_add_style(Music_Name_Lab, style, 0); // 应用中文字体

    Update_Music_UI();
    lv_obj_align(Music_Name_Lab, LV_ALIGN_CENTER, 0, -100);

    // ================= 2. 播放按钮 (中间) =================
    Music_Play_Btn = lv_btn_create(music_ui_container);
    lv_obj_set_size(Music_Play_Btn, 100, 100);
    lv_obj_set_style_bg_opa(Music_Play_Btn, LV_OPA_TRANSP, 0);
    lv_obj_set_style_shadow_width(Music_Play_Btn, 0, 0);
    lv_obj_set_style_bg_img_src(Music_Play_Btn, "A:play_On.png", 0);
    lv_obj_align(Music_Play_Btn, LV_ALIGN_CENTER, 0, 50);
    lv_obj_add_event_cb(Music_Play_Btn, Music_Play_Btn_Key, LV_EVENT_ALL, NULL);

    // ================= 3. 上一首按钮 (左侧) =================
    Music_Prev_Btn = lv_btn_create(music_ui_container);
    lv_obj_set_size(Music_Prev_Btn, 80, 80);
    lv_obj_set_style_bg_opa(Music_Prev_Btn, LV_OPA_TRANSP, 0);
    lv_obj_set_style_shadow_width(Music_Prev_Btn, 0, 0);
    lv_obj_set_style_bg_img_src(Music_Prev_Btn, "A:prev.png", 0);
    lv_obj_align(Music_Prev_Btn, LV_ALIGN_CENTER, -150, 50); // 稍微拉开点距离
    lv_obj_add_event_cb(Music_Prev_Btn, Music_Prev_Btn_Key, LV_EVENT_ALL, NULL);

    // ================= 4. 下一首按钮 (右侧) =================
    Music_Next_Btn = lv_btn_create(music_ui_container);
    lv_obj_set_size(Music_Next_Btn, 80, 80);
    lv_obj_set_style_bg_opa(Music_Next_Btn, LV_OPA_TRANSP, 0);
    lv_obj_set_style_shadow_width(Music_Next_Btn, 0, 0);
    lv_obj_set_style_bg_img_src(Music_Next_Btn, "A:next.png", 0);
    lv_obj_align(Music_Next_Btn, LV_ALIGN_CENTER, 150, 50); // 稍微拉开点距离
    lv_obj_add_event_cb(Music_Next_Btn, Music_Next_Btn_Key, LV_EVENT_ALL, NULL);
}