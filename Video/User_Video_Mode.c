#include "User_Video_Mode.h"

#define  VIDEO_PATH_NUM 3

//视频地址存放字符指针
char * Video_Path[] = {"1.avi", "2.avi", "3.avi"};
//视频指针数组下标
int Video_Flag = 0;

void Play_Video_Mode(char *LCD_path, 
                     int disp_width,    
                     int disp_height, 
                     int disp_x, 
                     int disp_y,
                     float volume,
                     int Start_S)
{
    //1、申请指令缓冲区
    char Video_Buf[1024];
    //2、指令拼接
    snprintf(Video_Buf, sizeof(Video_Buf), "gst-play-1.0\
                                 --videosink\
                                \"force-aspect-ratio=false\
                                ! \
                                \"video/x-raw\
                                ,width= %d,height=%d\"\
                                !\
                                kmssink\
                                device=%s \
                                render-rectangle=<%d,%d,%d,%d>\
                                \" \
                                --volume %.1f\
                                -s %d\
                                %s\
                                &",
             disp_width, disp_height, LCD_path, disp_x, disp_y, disp_width, disp_height, volume, Start_S,
             Video_Path[Video_Flag]);
    //3、执行指令   
    system(Video_Buf);

}


void Terminate_Video_Mode(void)
{
    //使用进程函数执行杀死播放器进程指令
    system("killall -9 gst-play-1.0");
}

void Perv_Video_Mode(char *LCD_path, 
                     int disp_width, 
                     int disp_height, 
                     int disp_x, 
                     int disp_y)
{
    //1、申请播放指令缓冲区
    char Perv_Video_Buf[1024];
    //2、却换播放视频范围及其视频
    //2.1、切换上一首（-1）
    Video_Flag -= 1; // video_Falg = Video_Flag - 1;
    // 2.2、控制播放范围
    if(Video_Flag < 0) {
        Video_Flag = VIDEO_PATH_NUM - 1;
    }

    //3、播放指令与视频继续拼接
    snprintf(Perv_Video_Buf, sizeof(Perv_Video_Buf), "gst-play-1.0\
                                 --videosink\
                                \"force-aspect-ratio=false\
                                ! \
                                \"video/x-raw\
                                ,width= %d,height=%d\"\
                                !\
                                kmssink\
                                device=%s \
                                render-rectangle=<%d,%d,%d,%d>\
                                \" \
                                %s\
                                &",
             disp_width, disp_height, LCD_path, disp_x, disp_y, disp_width, disp_height, Video_Path[Video_Flag]);
    //4、执行播放指令
    system(Perv_Video_Buf);
}

void Stop_Video_Mode(void)
{
    //暂停
    system("killall -STOP gst-play-1.0");
}

void Continue_Video_Mode(void)
{
    system("killall -CONT gst-play-1.0");
}

void Next_Video_Mode(char *LCD_path, 
                     int disp_width, 
                     int disp_height, 
                     int disp_x, 
                     int disp_y)
{
    //1、申请播放指令缓冲区
    char Next_Video_Buf[1024];
    //2、却换播放视频范围及其视频
    //2.1、切换上一首（+1）
    Video_Flag += 1; // video_Falg = Video_Flag + 1;
    // 2.2、控制播放范围
    if(Video_Flag > VIDEO_PATH_NUM - 1) {
        Video_Flag = 0;
    }

    //3、播放指令与视频继续拼接
    snprintf(Next_Video_Buf, sizeof(Next_Video_Buf), "gst-play-1.0\
                                 --videosink\
                                \"force-aspect-ratio=false\
                                ! \
                                \"video/x-raw\
                                ,width= %d,height=%d\"\
                                !\
                                kmssink\
                                device=%s \
                                render-rectangle=<%d,%d,%d,%d>\
                                \" \
                                %s\
                                &",
             disp_width, disp_height, LCD_path, disp_x, disp_y, disp_width, disp_height, Video_Path[Video_Flag]);
    //4、执行播放指令
    system(Next_Video_Buf);
}
