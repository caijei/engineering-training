#include "LVGL_Mode_GUI.h"
#include <stdio.h>

/* ================= 全局对象定义 ================= */
lv_obj_t * btn_buzzer = NULL; // 蜂鸣器按钮
lv_obj_t * btn1       = NULL; // LED1
lv_obj_t * btn2       = NULL; // LED2
lv_obj_t * btn3       = NULL; // LED3
lv_obj_t * btn4       = NULL; // LED4
lv_obj_t * btn5       = NULL; // 全部开启
lv_obj_t * btn6       = NULL; // 全部关闭

/* 标签对象 */
lv_obj_t * label_buzzer = NULL;
lv_obj_t * label1       = NULL;
lv_obj_t * label2       = NULL;
lv_obj_t * label3       = NULL;
lv_obj_t * label4       = NULL;
lv_obj_t * label5       = NULL;
lv_obj_t * label6       = NULL;
lv_obj_t * status_label = NULL; // 底部状态提示

/* LED状态标志 */
bool LED1_Static = false;
bool LED2_Static = false;
bool LED3_Static = false;
bool LED4_Static = false;

/* ================= 事件回调函数 ================= */

/* 蜂鸣器控制 (按住响，松开停) */
static void Buzzer_Key_Event(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * btn       = lv_event_get_target(e);

    if(code == LV_EVENT_PRESSED) {
        // 按下：开启蜂鸣器，按钮变橙色
        buzz_ctrl(0,1); // 假设1是开启
        lv_obj_set_style_bg_color(btn, lv_color_hex(0xFF9800), 0);
        if(status_label) lv_label_set_text(status_label, "蜂鸣器: 响");
    } else if(code == LV_EVENT_RELEASED) {
        // 松开：关闭蜂鸣器，按钮恢复灰色
        buzz_ctrl(0,0); // 假设0是关闭
        lv_obj_set_style_bg_color(btn, lv_palette_main(LV_PALETTE_GREY), 0);
        if(status_label) lv_label_set_text(status_label, "蜂鸣器: 停");
    }
}

/* LED1 控制 */
static void LED1_Key(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED) {
        LED1_Static = !LED1_Static;
        led_ctrl(0, LED1_Static ? 1 : 0); // 假设第一个参数是ID，第二个是状态

        if(LED1_Static) {
            lv_obj_set_style_bg_color(btn1, lv_color_hex(0xff0000), 0);
            lv_label_set_text(label1, "LED1 ON");
            if(status_label) lv_label_set_text(status_label, "LED1 已开启");
        } else {
            lv_obj_set_style_bg_color(btn1, lv_palette_main(LV_PALETTE_BLUE), 0);
            lv_label_set_text(label1, "LED1");
            if(status_label) lv_label_set_text(status_label, "LED1 已关闭");
        }
    }
}

/* LED2 控制 */
static void LED2_Key(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED) {
        LED2_Static = !LED2_Static;
        led_ctrl(1, LED2_Static ? 1 : 0);

        if(LED2_Static) {
            lv_obj_set_style_bg_color(btn2, lv_color_hex(0xff0000), 0);
            lv_label_set_text(label2, "LED2 ON");
            if(status_label) lv_label_set_text(status_label, "LED2 已开启");
        } else {
            lv_obj_set_style_bg_color(btn2, lv_palette_main(LV_PALETTE_BLUE), 0);
            lv_label_set_text(label2, "LED2");
            if(status_label) lv_label_set_text(status_label, "LED2 已关闭");
        }
    }
}

/* LED3 控制 */
static void LED3_Key(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED) {
        LED3_Static = !LED3_Static;
        led_ctrl(2, LED3_Static ? 1 : 0);

        if(LED3_Static) {
            lv_obj_set_style_bg_color(btn3, lv_color_hex(0xff0000), 0);
            lv_label_set_text(label3, "LED3 ON");
            if(status_label) lv_label_set_text(status_label, "LED3 已开启");
        } else {
            lv_obj_set_style_bg_color(btn3, lv_palette_main(LV_PALETTE_BLUE), 0);
            lv_label_set_text(label3, "LED3");
            if(status_label) lv_label_set_text(status_label, "LED3 已关闭");
        }
    }
}

/* LED4 控制 */
static void LED4_Key(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED) {
        LED4_Static = !LED4_Static;
        led_ctrl(3, LED4_Static ? 1 : 0);

        if(LED4_Static) {
            lv_obj_set_style_bg_color(btn4, lv_color_hex(0xff0000), 0);
            lv_label_set_text(label4, "LED4 ON");
            if(status_label) lv_label_set_text(status_label, "LED4 已开启");
        } else {
            lv_obj_set_style_bg_color(btn4, lv_palette_main(LV_PALETTE_BLUE), 0);
            lv_label_set_text(label4, "LED4");
            if(status_label) lv_label_set_text(status_label, "LED4 已关闭");
        }
    }
}

/* 全部开启 */
static void ALL_LED_ON(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED) {
        // 假设 led_ctrl 支持 -1 全控，不支持则循环调用
        led_ctrl(0, 1);
        led_ctrl(1, 1);
        led_ctrl(2, 1);
        led_ctrl(3, 1);

        // 更新状态变量
        LED1_Static = true;
        LED2_Static = true;
        LED3_Static = true;
        LED4_Static = true;

        // 更新按钮样式(红)
        lv_obj_set_style_bg_color(btn1, lv_color_hex(0xff0000), 0);
        lv_obj_set_style_bg_color(btn2, lv_color_hex(0xff0000), 0);
        lv_obj_set_style_bg_color(btn3, lv_color_hex(0xff0000), 0);
        lv_obj_set_style_bg_color(btn4, lv_color_hex(0xff0000), 0);

        // 更新文本
        lv_label_set_text(label1, "LED1 ON");
        lv_label_set_text(label2, "LED2 ON");
        lv_label_set_text(label3, "LED3 ON");
        lv_label_set_text(label4, "LED4 ON");

        if(status_label) lv_label_set_text(status_label, "所有灯光已开启");
    }
}

/* 全部关闭 */
static void ALL_LED_OFF(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED) {
        led_ctrl(0, 0);
        led_ctrl(1, 0);
        led_ctrl(2, 0);
        led_ctrl(3, 0);

        // 更新状态变量
        LED1_Static = false;
        LED2_Static = false;
        LED3_Static = false;
        LED4_Static = false;

        // 更新按钮样式(蓝)
        lv_obj_set_style_bg_color(btn1, lv_palette_main(LV_PALETTE_BLUE), 0);
        lv_obj_set_style_bg_color(btn2, lv_palette_main(LV_PALETTE_BLUE), 0);
        lv_obj_set_style_bg_color(btn3, lv_palette_main(LV_PALETTE_BLUE), 0);
        lv_obj_set_style_bg_color(btn4, lv_palette_main(LV_PALETTE_BLUE), 0);

        // 更新文本
        lv_label_set_text(label1, "LED1");
        lv_label_set_text(label2, "LED2");
        lv_label_set_text(label3, "LED3");
        lv_label_set_text(label4, "LED4");

        if(status_label) lv_label_set_text(status_label, "所有灯光已关闭");
    }
}

/* ================= GUI 初始化主入口 ================= */
// 接收一个字体样式参数，方便显示中文
void LVGL_Mode_Gui(lv_style_t * font_style)
{
    // 1. 创建背景屏幕
    lv_obj_t * screen = lv_obj_create(NULL);
    lv_scr_load(screen);
    lv_obj_set_style_bg_color(screen, lv_color_hex(0xFFFFFF), 0); // 白色背景

    /* --- 布局参数 --- */
    int btn_w = 130; // 普通按钮宽
    int btn_h = 70;  // 普通按钮高
    int gap   = 30;  // 左右间距

    // Y轴位置定义 (基于 Center)
    int y_buzz = -180; // 顶部
    int y_led  = -40;  // 中间
    int y_ctrl = 120;  // 底部

    /* ================= Top: 蜂鸣器 (Buzzer) ================= */
    btn_buzzer = lv_btn_create(screen);
    lv_obj_set_size(btn_buzzer, 180, 80); // 蜂鸣器按钮大一点
    lv_obj_align(btn_buzzer, LV_ALIGN_CENTER, 0, y_buzz);
    lv_obj_set_style_bg_color(btn_buzzer, lv_palette_main(LV_PALETTE_GREY), 0); // 默认灰色
    // 关键：绑定 ALL 事件以捕获按下和松开
    lv_obj_add_event_cb(btn_buzzer, Buzzer_Key_Event, LV_EVENT_ALL, NULL);

    label_buzzer = lv_label_create(btn_buzzer);
    lv_label_set_text(label_buzzer, "Buzzer");
    lv_obj_set_style_text_font(label_buzzer, &lv_font_montserrat_20, 0); // 英文标签不需要改
    lv_obj_center(label_buzzer);

    /* ================= Middle: 4个 LED ================= */

    // LED 1
    btn1 = lv_btn_create(screen);
    lv_obj_set_size(btn1, btn_w, btn_h);
    lv_obj_align(btn1, LV_ALIGN_CENTER, -(btn_w * 1.5 + gap * 1.5), y_led);
    lv_obj_add_event_cb(btn1, LED1_Key, LV_EVENT_CLICKED, NULL);
    label1 = lv_label_create(btn1);
    lv_label_set_text(label1, "LED1");
    lv_obj_center(label1);

    // LED 2
    btn2 = lv_btn_create(screen);
    lv_obj_set_size(btn2, btn_w, btn_h);
    lv_obj_align(btn2, LV_ALIGN_CENTER, -(btn_w * 0.5 + gap * 0.5), y_led);
    lv_obj_add_event_cb(btn2, LED2_Key, LV_EVENT_CLICKED, NULL);
    label2 = lv_label_create(btn2);
    lv_label_set_text(label2, "LED2");
    lv_obj_center(label2);

    // LED 3
    btn3 = lv_btn_create(screen);
    lv_obj_set_size(btn3, btn_w, btn_h);
    lv_obj_align(btn3, LV_ALIGN_CENTER, (btn_w * 0.5 + gap * 0.5), y_led);
    lv_obj_add_event_cb(btn3, LED3_Key, LV_EVENT_CLICKED, NULL);
    label3 = lv_label_create(btn3);
    lv_label_set_text(label3, "LED3");
    lv_obj_center(label3);

    // LED 4
    btn4 = lv_btn_create(screen);
    lv_obj_set_size(btn4, btn_w, btn_h);
    lv_obj_align(btn4, LV_ALIGN_CENTER, (btn_w * 1.5 + gap * 1.5), y_led);
    lv_obj_add_event_cb(btn4, LED4_Key, LV_EVENT_CLICKED, NULL);
    label4 = lv_label_create(btn4);
    lv_label_set_text(label4, "LED4");
    lv_obj_center(label4);

    /* ================= Bottom: 全控按钮 ================= */

    // LED ALL ON
    btn5 = lv_btn_create(screen);
    lv_obj_set_size(btn5, 160, 70);
    lv_obj_align(btn5, LV_ALIGN_CENTER, -100, y_ctrl);
    lv_obj_set_style_bg_color(btn5, lv_color_hex(0x4CAF50), 0); // 绿色
    lv_obj_add_event_cb(btn5, ALL_LED_ON, LV_EVENT_CLICKED, NULL);
    label5 = lv_label_create(btn5);
    lv_label_set_text(label5, "LED_ALL_ON");
    lv_obj_set_style_text_font(label5, &lv_font_montserrat_18, 0);
    lv_obj_center(label5);

    // LED ALL OFF
    btn6 = lv_btn_create(screen);
    lv_obj_set_size(btn6, 160, 70);
    lv_obj_align(btn6, LV_ALIGN_CENTER, 100, y_ctrl);
    lv_obj_set_style_bg_color(btn6, lv_color_hex(0x607D8B), 0); // 灰蓝
    lv_obj_add_event_cb(btn6, ALL_LED_OFF, LV_EVENT_CLICKED, NULL);
    label6 = lv_label_create(btn6);
    lv_label_set_text(label6, "LED_ALL_OFF");
    lv_obj_set_style_text_font(label6, &lv_font_montserrat_18, 0);
    lv_obj_center(label6);

    /* ================= 底部状态栏 ================= */
    status_label = lv_label_create(screen);
    lv_label_set_text(status_label, "准备就绪");

    // ★★★ 关键：应用传入的字体样式，支持中文 ★★★
    if(font_style) {
        lv_obj_add_style(status_label, font_style, 0);
    }

    lv_obj_set_style_text_color(status_label, lv_color_hex(0x000000), 0);
    lv_obj_align(status_label, LV_ALIGN_BOTTOM_MID, 0, -10);
}