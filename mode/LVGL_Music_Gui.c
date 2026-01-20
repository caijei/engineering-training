#include "LVGL_Music_Gui.h"
#include "Music_Mode.h"
#include <stdbool.h>

bool Play_Or_Terminate_Status = false;

lv_obj_t * Music_Name_Lab = NULL;
lv_obj_t * Music_Play_Btn = NULL;
lv_obj_t * Music_Prev_Btn = NULL; // 新增：上一首对象
lv_obj_t * Music_Next_Btn = NULL; // 新增：下一首对象

// 辅助函数：更新界面上的歌名
static void Update_Music_UI(void)
{
    if(Music_Name_Lab) {
        char buf[256];
        snprintf(buf, sizeof(buf), "%s", Music_Name[Music_Flag]);
        lv_label_set_text(Music_Name_Lab, buf);
    }
}

// 播放/暂停 按钮回调
static void Music_Play_Btn_Key(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED) {
        Play_Or_Terminate_Status = !Play_Or_Terminate_Status;
        if(Play_Or_Terminate_Status) {
            // 播放状态：显示暂停图标
            lv_obj_set_style_bg_img_src(Music_Play_Btn, "A:play_Off.png", 0);
            Play_Music_Mode();
        } else {
            // 停止状态：显示播放图标
            lv_obj_set_style_bg_img_src(Music_Play_Btn, "A:play_On.png", 0);
            Terminate_Music_Mode();
        }
    }
}

// ★★★ 新增：上一首 按钮回调 ★★★
static void Music_Prev_Btn_Key(lv_event_t * e)
{
    if(lv_event_get_code(e) == LV_EVENT_CLICKED) {
        Prev_Music_Mode(); // 调用上一首逻辑 (保持原函数名拼写)
        Update_Music_UI(); // 更新歌名

        // 切歌后自动变成播放状态，更新播放按钮图标
        Play_Or_Terminate_Status = true;
        lv_obj_set_style_bg_img_src(Music_Play_Btn, "A:play_Off.png", 0);
    }
}

// 下一首 按钮回调
static void Music_Next_Btn_Key(lv_event_t * e)
{
    if(lv_event_get_code(e) == LV_EVENT_CLICKED) {
        Next_Music_Mode(); // 调用下一首逻辑
        Update_Music_UI(); // 更新歌名

        // 切歌后自动变成播放状态，更新播放按钮图标
        Play_Or_Terminate_Status = true;
        lv_obj_set_style_bg_img_src(Music_Play_Btn, "A:play_Off.png", 0);
    }
}

void Music_Mode_Gui(lv_style_t * style)
{
    // ================= 1. 歌名标签 =================
    Music_Name_Lab = lv_label_create(lv_scr_act());
    lv_label_set_long_mode(Music_Name_Lab, LV_LABEL_LONG_SCROLL_CIRCULAR);
    lv_obj_set_width(Music_Name_Lab, 300);                                // 稍微加宽一点
    lv_obj_set_style_text_align(Music_Name_Lab, LV_TEXT_ALIGN_CENTER, 0); // 文字居中

    if(style) lv_obj_add_style(Music_Name_Lab, style, 0);

    Update_Music_UI();
    lv_obj_align(Music_Name_Lab, LV_ALIGN_CENTER, 0, -80); // 放在上方

    // ================= 2. 播放按钮 (中间) =================
    Music_Play_Btn = lv_btn_create(lv_scr_act());
    lv_obj_set_size(Music_Play_Btn, 100, 100);

    // 设置透明背景，去掉原本的灰色方块
    lv_obj_set_style_bg_opa(Music_Play_Btn, LV_OPA_TRANSP, 0);
    lv_obj_set_style_shadow_width(Music_Play_Btn, 0, 0);

    // 设置图标
    lv_obj_set_style_bg_img_src(Music_Play_Btn, "A:play_On.png", 0);

    // 居中显示
    lv_obj_align(Music_Play_Btn, LV_ALIGN_CENTER, 0, 50);
    lv_obj_add_event_cb(Music_Play_Btn, Music_Play_Btn_Key, LV_EVENT_ALL, NULL);

    // ================= 3. 上一首按钮 (左侧) =================
    Music_Prev_Btn = lv_btn_create(lv_scr_act());
    lv_obj_set_size(Music_Prev_Btn, 80, 80); // 稍微小一点

    // 透明背景
    lv_obj_set_style_bg_opa(Music_Prev_Btn, LV_OPA_TRANSP, 0);
    lv_obj_set_style_shadow_width(Music_Prev_Btn, 0, 0);

    // ★★★ 设置图片：prev.png ★★★
    lv_obj_set_style_bg_img_src(Music_Prev_Btn, "A:prev.png", 0);

    // 位置：在中间按钮的左边 120像素
    lv_obj_align(Music_Prev_Btn, LV_ALIGN_CENTER, -120, 50);
    lv_obj_add_event_cb(Music_Prev_Btn, Music_Prev_Btn_Key, LV_EVENT_ALL, NULL);

    // ================= 4. 下一首按钮 (右侧) =================
    Music_Next_Btn = lv_btn_create(lv_scr_act());
    lv_obj_set_size(Music_Next_Btn, 80, 80); // 稍微小一点

    // 透明背景
    lv_obj_set_style_bg_opa(Music_Next_Btn, LV_OPA_TRANSP, 0);
    lv_obj_set_style_shadow_width(Music_Next_Btn, 0, 0);

    // ★★★ 设置图片：next.png ★★★
    lv_obj_set_style_bg_img_src(Music_Next_Btn, "A:next.png", 0);

    // 位置：在中间按钮的右边 120像素
    lv_obj_align(Music_Next_Btn, LV_ALIGN_CENTER, 120, 50);
    lv_obj_add_event_cb(Music_Next_Btn, Music_Next_Btn_Key, LV_EVENT_ALL, NULL);
}