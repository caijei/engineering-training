#include "Freetype_Font_Init.h"

void Font_Init(char * FontPathName, int FontSize, lv_style_t * style)
{
    info.name   = FontPathName; // 字体文件路径（名称）
    info.weight = FontSize;     // 字体大小（8~48字号）
    info.style  = FT_FONT_STYLE_NORMAL;
    info.mem    = NULL;
    if(!lv_ft_font_init(&info)) {
        LV_LOG_ERROR("create failed.");
    }

    lv_style_init(style);
    lv_style_set_text_font(style, info.font);
    lv_style_set_text_align(style, LV_TEXT_ALIGN_CENTER);
}