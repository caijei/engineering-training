#ifndef __USER_VIDEO_MODE_H
#define __USER_VIDEO_MODE_H
#include <stdio.h>          //C语言标准输入输出库文件
#include <stdlib.h>         //C语言标准库
#include <string.h>         //C语言标准字符串库文件

//声明播放函数
void Play_Video_Mode(char *LCD_path, 
                     int disp_width,    
                     int disp_height, 
                     int disp_x, 
                     int disp_y,
                     float volume,
                     int Start_S);
//声明终止函数
void Terminate_Video_Mode(void);
//声明切换上一首函数
void Perv_Video_Mode(char *LCD_path, 
                     int disp_width, 
                     int disp_height, 
                     int disp_x, 
                     int disp_y);
//声明暂时停止播放函数
void Stop_Video_Mode(void);
//声明取消暂停播放函数
void Continue_Video_Mode(void);
//声明切换下一首函数
void Next_Video_Mode(char *LCD_path, 
                     int disp_width, 
                     int disp_height, 
                     int disp_x, 
                     int disp_y);

#endif