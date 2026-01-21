#include "img_photo.h"
#include "../mode/User_Lvgl_Dashboard.h"
#include <stdio.h>

// 全局容器
static lv_obj_t * photo_cont      = NULL;
static lv_obj_t * img_box         = NULL; // 【新增】专门放图片的容器，位于底层
static lv_obj_t * current_img_obj = NULL; // 当前显示的图片对象

// 清除当前图片
static void clear_current_img(void)
{
    if(current_img_obj != NULL && lv_obj_is_valid(current_img_obj)) {
        lv_obj_del(current_img_obj);
        current_img_obj = NULL;
    }
}

// 显示 JPG
static void Show_JPG(void)
{
    clear_current_img();
    // 注意：父对象是 img_box
    current_img_obj = lv_img_create(img_box);
    lv_img_set_src(current_img_obj, "A:1.jpg");
    lv_obj_center(current_img_obj);
}

// 显示 PNG
static void Show_PNG(void)
{
    clear_current_img();
    current_img_obj = lv_img_create(img_box);
    lv_img_set_src(current_img_obj, "A:2.png");
    lv_obj_center(current_img_obj);
}

// 显示 GIF
static void Show_GIF(void)
{
    clear_current_img();
    current_img_obj = lv_gif_create(img_box);
    lv_gif_set_src(current_img_obj, "A:3.gif");
    lv_obj_center(current_img_obj);
}

// 底部切换按钮回调
static void Tab_Btn_Handler(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    intptr_t type        = (intptr_t)lv_event_get_user_data(e);

    if(code == LV_EVENT_CLICKED) {
        if(type == 1)
            Show_JPG();
        else if(type == 2)
            Show_PNG();
        else if(type == 3)
            Show_GIF();
    }
}

// 退出按钮回调
static void Exit_Photo_Handler(lv_event_t * e)
{
    if(lv_event_get_code(e) == LV_EVENT_CLICKED) {
        clear_current_img();

        if(photo_cont != NULL) {
            lv_obj_del(photo_cont);
            photo_cont = NULL;
            img_box    = NULL; // 记得清空指针
        }

        if(dashboard_screen != NULL) {
            lv_scr_load(dashboard_screen);
        }
    }
}

void Photo_Mode_Gui(lv_style_t * font_style)
{
    // 1. 创建最底层背景容器
    photo_cont = lv_obj_create(lv_scr_act());
    lv_obj_set_size(photo_cont, 1024, 600);
    lv_obj_set_style_bg_color(photo_cont, lv_color_hex(0x000000), 0); // 纯黑背景
    lv_obj_set_style_border_width(photo_cont, 0, 0);
    lv_obj_center(photo_cont);

    // 2. 【关键】创建图片层容器 (先创建，位于底部)
    img_box = lv_obj_create(photo_cont);
    lv_obj_set_size(img_box, 1024, 600);
    lv_obj_center(img_box);
    lv_obj_set_style_bg_opa(img_box, LV_OPA_TRANSP, 0); // 透明，透出底色
    lv_obj_set_style_border_width(img_box, 0, 0);
    // 禁用滚动，防止图片过大导致界面错位
    lv_obj_clear_flag(img_box, LV_OBJ_FLAG_SCROLLABLE);

    // 3. 【关键】创建UI层 - 返回按钮 (后创建，位于上层)
    lv_obj_t * btn_back = lv_btn_create(photo_cont);
    lv_obj_set_size(btn_back, 100, 50);
    lv_obj_align(btn_back, LV_ALIGN_TOP_LEFT, 20, 20);
    lv_obj_set_style_bg_color(btn_back, lv_color_hex(0x000000), 0);
    lv_obj_set_style_bg_opa(btn_back, LV_OPA_60, 0); // 半透明黑色背景，防遮挡
    lv_obj_add_event_cb(btn_back, Exit_Photo_Handler, LV_EVENT_CLICKED, NULL);

    lv_obj_t * lbl_back = lv_label_create(btn_back);
    lv_label_set_text(lbl_back, LV_SYMBOL_LEFT " Back");
    lv_obj_set_style_text_color(lbl_back, lv_color_white(), 0);
    lv_obj_center(lbl_back);

    // 4. 标题 (位于上层)
    lv_obj_t * title = lv_label_create(photo_cont);
    lv_label_set_text(title, "GALLERY");
    lv_obj_set_style_text_font(title, &lv_font_montserrat_32, 0);
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), 0);
    // 给文字加个半透明背景，防止看不清
    lv_obj_set_style_bg_color(title, lv_color_hex(0x000000), 0);
    lv_obj_set_style_bg_opa(title, LV_OPA_40, 0);
    lv_obj_set_style_pad_all(title, 5, 0);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 25);

    // 5. 【关键】创建UI层 - 底部切换栏 (后创建，位于上层)
    lv_obj_t * btn_area = lv_obj_create(photo_cont);
    lv_obj_set_size(btn_area, 600, 100);
    lv_obj_align(btn_area, LV_ALIGN_BOTTOM_MID, 0, -20);
    // 设为半透明背景，确保在图片上方也能看清按钮
    lv_obj_set_style_bg_color(btn_area, lv_color_hex(0x000000), 0);
    lv_obj_set_style_bg_opa(btn_area, LV_OPA_50, 0);
    lv_obj_set_style_border_width(btn_area, 0, 0);
    lv_obj_set_style_radius(btn_area, 20, 0);
    lv_obj_set_flex_flow(btn_area, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(btn_area, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_gap(btn_area, 30, 0);

    // 按钮样式
    static lv_style_t style_btn;
    lv_style_init(&style_btn);
    lv_style_set_radius(&style_btn, 10);
    lv_style_set_bg_color(&style_btn, lv_color_hex(0x404040));
    lv_style_set_bg_opa(&style_btn, LV_OPA_COVER);
    lv_style_set_text_color(&style_btn, lv_color_white());

    // JPG 按钮
    lv_obj_t * btn_jpg = lv_btn_create(btn_area);
    lv_obj_set_size(btn_jpg, 100, 50);
    lv_obj_add_style(btn_jpg, &style_btn, 0);
    lv_obj_add_event_cb(btn_jpg, Tab_Btn_Handler, LV_EVENT_CLICKED, (void *)1);
    lv_obj_t * l1 = lv_label_create(btn_jpg);
    lv_label_set_text(l1, "JPG");
    lv_obj_center(l1);

    // PNG 按钮
    lv_obj_t * btn_png = lv_btn_create(btn_area);
    lv_obj_set_size(btn_png, 100, 50);
    lv_obj_add_style(btn_png, &style_btn, 0);
    lv_obj_add_event_cb(btn_png, Tab_Btn_Handler, LV_EVENT_CLICKED, (void *)2);
    lv_obj_t * l2 = lv_label_create(btn_png);
    lv_label_set_text(l2, "PNG");
    lv_obj_center(l2);

    // GIF 按钮
    lv_obj_t * btn_gif = lv_btn_create(btn_area);
    lv_obj_set_size(btn_gif, 100, 50);
    lv_obj_add_style(btn_gif, &style_btn, 0);
    lv_obj_add_event_cb(btn_gif, Tab_Btn_Handler, LV_EVENT_CLICKED, (void *)3);
    lv_obj_t * l3 = lv_label_create(btn_gif);
    lv_label_set_text(l3, "GIF");
    lv_obj_center(l3);

    // 6. 默认显示第一张
    Show_JPG();
}