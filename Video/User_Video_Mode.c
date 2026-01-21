#include "User_Video_Mode.h"

// 视频文件列表 (确保文件名和路径正确)
#define VIDEO_COUNT 3
char * Video_Path[VIDEO_COUNT] = {"1.avi", "2.avi", "3.avi"};
int Video_Flag                 = 0;

/*
 * 核心播放函数
 * LCD_path: DRM设备路径 (通常是 /dev/dri/card0)
 * disp_w, disp_h: 视频显示的宽度和高度
 * disp_x, disp_y: 视频显示的起始坐标(左上角)
 */
void Play_Video_Mode(char * LCD_path, int disp_w, int disp_h, int disp_x, int disp_y, float volume)
{
    // 1. 先清理可能残留的进程
    Terminate_Video_Mode();

    // 2. 拼接指令
    // 注意：render-rectangle=<%d,%d,%d,%d> 对应 <x, y, w, h>
    // 我们强制指定 kmssink 渲染到我们在 LVGL 里预留的那个“窗口”区域
    char cmd_buf[1024];

    snprintf(cmd_buf, sizeof(cmd_buf),
             "gst-play-1.0 --videosink "
             "\"force-aspect-ratio=false ! "
             "video/x-raw,width=%d,height=%d ! "
             "kmssink device=%s render-rectangle=<%d,%d,%d,%d>\" "
             "--volume %.1f %s &",
             disp_w, disp_h,                 // 缩放分辨率
             LCD_path,                       // DRM设备
             disp_x, disp_y, disp_w, disp_h, // 渲染矩形区域
             volume,                         // 音量
             Video_Path[Video_Flag]          // 文件名
    );

    printf("Executing: %s\n", cmd_buf); // 调试打印
    system(cmd_buf);
}

void Terminate_Video_Mode(void)
{
    // 强杀进程，加 2>/dev/null 屏蔽报错信息
    system("killall -9 gst-play-1.0 2>/dev/null");
}

void Stop_Video_Mode(void)
{
    system("killall -STOP gst-play-1.0 2>/dev/null");
}

void Continue_Video_Mode(void)
{
    system("killall -CONT gst-play-1.0 2>/dev/null");
}

// 上一个
void Prev_Video_Mode(char * LCD_path, int w, int h, int x, int y)
{
    Video_Flag--;
    if(Video_Flag < 0) Video_Flag = VIDEO_COUNT - 1;
    Play_Video_Mode(LCD_path, w, h, x, y, 1.0);
}

// 下一个
void Next_Video_Mode(char * LCD_path, int w, int h, int x, int y)
{
    Video_Flag++;
    if(Video_Flag > VIDEO_COUNT - 1) Video_Flag = 0;
    Play_Video_Mode(LCD_path, w, h, x, y, 1.0);
}