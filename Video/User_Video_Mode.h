#ifndef __USER_VIDEO_MODE_H
#define __USER_VIDEO_MODE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern char * Video_Path[];
extern int Video_Flag;

void Play_Video_Mode(char * LCD_path, int disp_w, int disp_h, int disp_x, int disp_y, float volume);
void Terminate_Video_Mode(void);
void Stop_Video_Mode(void);
void Continue_Video_Mode(void);
void Prev_Video_Mode(char * LCD_path, int w, int h, int x, int y);
void Next_Video_Mode(char * LCD_path, int w, int h, int x, int y);

#endif