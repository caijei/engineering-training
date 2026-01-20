#include "img_photo.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <pthread.h>

void JPG_Mode(void)
{
    lv_obj_t * jpg_img = lv_img_create(lv_scr_act());
    lv_img_set_src(jpg_img, "A:1.jpg"); // 需确保文件系统已挂载且文件存在
    lv_obj_center(jpg_img);
}

void PNG_Mode(void)
{
    lv_obj_t * png_img = lv_img_create(lv_scr_act());
    lv_img_set_src(png_img, "A:2.png");
    lv_obj_center(png_img);
}

void GIF_Mode(void)
{
    lv_obj_t * gif_img = lv_gif_create(lv_scr_act());
    lv_gif_set_src(gif_img, "A:3.gif");
    lv_obj_center(gif_img);
}