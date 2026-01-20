#ifndef __FREETYPE_FONT_INIT_H
#define __FREETYPE_FONT_INIT_H
#include "LVGL_Mode_GUI.h"

lv_ft_info_t info;
lv_style_t style;

// 函数声明
void Font_Init(char * FontPathName, int FontSize, lv_style_t * style);

#endif