#ifndef __MUSIC_MODE_H
#define __MUSIC_MODE_H
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h> // system函数需要
#include "LVGL_Mode_GUI.h"

#define MUSIC_NAME_SIZE 3

// 这里只用 extern 声明，不要赋值！
extern char * Music_Name[MUSIC_NAME_SIZE];       // 歌名（中文）
extern char * Music_File_Names[MUSIC_NAME_SIZE]; // 文件名（英文）
extern int Music_Flag;                           // 当前播放索引

void Play_Music_Mode(void);
void Stop_Music_Mode(void);
void Next_Music_Mode(void);
void Prev_Music_Mode(void);
void Continue_Music_Mode(void);
void Terminate_Music_Mode(void);
#endif