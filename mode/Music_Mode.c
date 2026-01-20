#include "Music_Mode.h"

// 1. 定义歌名 (用于显示)
char * Music_Name[MUSIC_NAME_SIZE] = {"水手 - 郑智化", 
                                      "稻香 - 周杰伦", 
                                      "海阔天空 - Beyond"};

// 2. 定义文件名
char * Music_File_Names[MUSIC_NAME_SIZE] = {"shuishou.mp3",
                                            "daoxiang.mp3", 
                                            "haikuotiankong.mp3"};

// 3. 定义标志位
int Music_Flag = 0;

void Play_Music_Mode(void)
{
    char buf[100];
    // 使用 Music_File_Names
    snprintf(buf, sizeof(buf), "play %s &", Music_File_Names[Music_Flag]);
    system(buf);
}

void Stop_Music_Mode(void)
{
    system("killall -STOP play"); // 不需要 &，这是控制命令
}

void Next_Music_Mode(void)
{
    Terminate_Music_Mode(); // 切歌前先杀掉上一个
    Music_Flag++;
    if(Music_Flag > MUSIC_NAME_SIZE - 1) {
        Music_Flag = 0;
    }
    Play_Music_Mode(); // 直接调用播放函数复用逻辑
}

void Prev_Music_Mode(void)
{
    Terminate_Music_Mode();
    Music_Flag--;
    if(Music_Flag < 0) {
        Music_Flag = MUSIC_NAME_SIZE - 1;
    }
    Play_Music_Mode();
}

void Continue_Music_Mode(void)
{
    system("killall -CONT play");
}

void Terminate_Music_Mode(void)
{
    // 加一个 2>/dev/null 防止没有进程时报错刷屏
    system("killall -9 play 2>/dev/null");
}