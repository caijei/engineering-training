#include "Stopwatch_Mode.h"
#include <stdio.h>

// 全局变量
static lv_obj_t * stopwatch_cont = NULL;
static lv_obj_t * time_label     = NULL;
static lv_timer_t * timer        = NULL;

static uint32_t start_tick   = 0; // 开始时刻
static uint32_t elapsed_time = 0; // 已经流逝的时间(ms)
static bool is_running       = false;

// 定时器回调：刷新界面显示
static void stopwatch_timer_cb(lv_timer_t * t)
{
    if(is_running) {
        // 计算当前总耗时 = 之前的累计时间 + (当前时刻 - 刚点击开始的时刻)
        uint32_t current_elapsed = elapsed_time + (lv_tick_get() - start_tick);

        // 格式化时间
        uint32_t ms  = (current_elapsed % 1000) / 10; // 显示两位毫秒
        uint32_t sec = (current_elapsed / 1000) % 60;
        uint32_t min = (current_elapsed / 60000) % 60;

        char buf[32];
        snprintf(buf, sizeof(buf), "%02d:%02d.%02d", min, sec, ms);
        lv_label_set_text(time_label, buf);
    }
}

// 开始按钮
static void Start_Btn_Handler(lv_event_t * e)
{
    if(lv_event_get_code(e) == LV_EVENT_CLICKED) {
        if(!is_running) {
            is_running = true;
            start_tick = lv_tick_get(); // 记录起跑时刻

            // 启动或恢复定时器
            if(timer) lv_timer_resume(timer);
        }
    }
}

// 暂停按钮
static void Pause_Btn_Handler(lv_event_t * e)
{
    if(lv_event_get_code(e) == LV_EVENT_CLICKED) {
        if(is_running) {
            is_running = false;
            // 累加这段时间到 elapsed_time
            elapsed_time += (lv_tick_get() - start_tick);

            if(timer) lv_timer_pause(timer);
        }
    }
}

// 重置按钮
static void Reset_Btn_Handler(lv_event_t * e)
{
    if(lv_event_get_code(e) == LV_EVENT_CLICKED) {
        is_running   = false;
        elapsed_time = 0;
        if(timer) lv_timer_pause(timer);

        // 归零显示
        lv_label_set_text(time_label, "00:00.00");
    }
}

// 退出按钮
static void Exit_Btn_Handler(lv_event_t * e)
{
    if(lv_event_get_code(e) == LV_EVENT_CLICKED) {
        // 1. 清理资源
        if(timer) {
            lv_timer_del(timer);
            timer = NULL;
        }
        is_running   = false;
        elapsed_time = 0;

        // 2. 删除容器
        if(stopwatch_cont) {
            lv_obj_del(stopwatch_cont);
            stopwatch_cont = NULL;
        }

        // 3. 返回主界面
        if(dashboard_screen) {
            lv_scr_load(dashboard_screen);
        }
    }
}

void Stopwatch_Mode_Gui(lv_style_t * font_style)
{
    // 1. 创建全屏容器 (深蓝色科技风背景)
    stopwatch_cont = lv_obj_create(lv_scr_act());
    lv_obj_set_size(stopwatch_cont, 1024, 600);
    lv_obj_set_style_bg_color(stopwatch_cont, lv_color_hex(0x0F172A), 0); // 深蓝灰
    lv_obj_set_style_border_width(stopwatch_cont, 0, 0);
    lv_obj_center(stopwatch_cont);

    // 2. 标题
    lv_obj_t * title = lv_label_create(stopwatch_cont);
    lv_label_set_text(title, "STOPWATCH");
    if(font_style) lv_obj_add_style(title, font_style, 0);
    lv_obj_set_style_text_color(title, lv_color_hex(0x64748B), 0);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 40);

    // 3. 时间显示大字
    time_label = lv_label_create(stopwatch_cont);
    lv_label_set_text(time_label, "00:00.00");
    lv_obj_set_style_text_font(time_label, &lv_font_montserrat_48, 0);
    lv_obj_set_style_text_color(time_label, lv_color_hex(0x38BDF8), 0); // 亮天蓝

    // [修复] 删除了不支持的 text_shadow API 调用
    lv_obj_center(time_label);

    // 4. 控制按钮容器
    lv_obj_t * btn_area = lv_obj_create(stopwatch_cont);
    lv_obj_set_size(btn_area, 600, 120);
    lv_obj_align(btn_area, LV_ALIGN_BOTTOM_MID, 0, -80);
    lv_obj_set_style_bg_opa(btn_area, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(btn_area, 0, 0);
    lv_obj_set_flex_flow(btn_area, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(btn_area, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_gap(btn_area, 40, 0);

    // [开始] 按钮
    lv_obj_t * btn_start = lv_btn_create(btn_area);
    lv_obj_set_size(btn_start, 140, 60);
    lv_obj_set_style_bg_color(btn_start, lv_color_hex(0x22C55E), 0); // 绿色
    lv_obj_add_event_cb(btn_start, Start_Btn_Handler, LV_EVENT_CLICKED, NULL);
    lv_obj_t * lbl_start = lv_label_create(btn_start);
    lv_label_set_text(lbl_start, LV_SYMBOL_PLAY " Start");
    lv_obj_center(lbl_start);

    // [暂停] 按钮
    lv_obj_t * btn_pause = lv_btn_create(btn_area);
    lv_obj_set_size(btn_pause, 140, 60);
    lv_obj_set_style_bg_color(btn_pause, lv_color_hex(0xEAB308), 0); // 黄色
    lv_obj_add_event_cb(btn_pause, Pause_Btn_Handler, LV_EVENT_CLICKED, NULL);
    lv_obj_t * lbl_pause = lv_label_create(btn_pause);
    lv_label_set_text(lbl_pause, LV_SYMBOL_PAUSE " Pause");
    lv_obj_center(lbl_pause);

    // [重置] 按钮
    lv_obj_t * btn_reset = lv_btn_create(btn_area);
    lv_obj_set_size(btn_reset, 140, 60);
    lv_obj_set_style_bg_color(btn_reset, lv_color_hex(0xEF4444), 0); // 红色
    lv_obj_add_event_cb(btn_reset, Reset_Btn_Handler, LV_EVENT_CLICKED, NULL);
    lv_obj_t * lbl_reset = lv_label_create(btn_reset);
    lv_label_set_text(lbl_reset, LV_SYMBOL_REFRESH " Reset");
    lv_obj_center(lbl_reset);

    // 5. 退出按钮 (左上角)
    lv_obj_t * btn_back = lv_btn_create(stopwatch_cont);
    lv_obj_set_size(btn_back, 100, 50);
    lv_obj_align(btn_back, LV_ALIGN_TOP_LEFT, 20, 20);
    lv_obj_set_style_bg_color(btn_back, lv_color_hex(0x475569), 0);
    lv_obj_add_event_cb(btn_back, Exit_Btn_Handler, LV_EVENT_CLICKED, NULL);
    lv_obj_t * lbl_back = lv_label_create(btn_back);
    lv_label_set_text(lbl_back, LV_SYMBOL_LEFT " Back");
    lv_obj_center(lbl_back);

    // 6. 创建定时器，每30ms刷新一次显示
    timer = lv_timer_create(stopwatch_timer_cb, 30, NULL);
    lv_timer_pause(timer); // 默认暂停
}