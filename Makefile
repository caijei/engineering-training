#
# Makefile
#

CC = aarch64-linux-gcc
LVGL_DIR_NAME ?= lvgl
LVGL_DIR ?= ${shell pwd}
CFLAGS ?= -O3 -g0 -I$(LVGL_DIR)/ -I freetype_tmp/include/freetype2
LDFLAGS ?= -lm -L./freetype_tmp/lib/ -lfreetype -lpthread
BIN = demo

MAINSRC = ./main.c \
          ./mode/LED.c \
          ./mode/buzzer.c \
          ./mode/LVGL_Mode_GUI.c \
		  ./mode/img_photo.c \
		  ./mode/Freetype_Font_Init.c \
		  ./mode/Car_Dashboard.c  \
		  ./mode/Music_Mode.c	\
		  ./mode/LVGL_Music_Gui.c \
		  ./Video/User_Lvgl_Video_Mode_Gui.c \
          ./Video/User_Video_Mode.c \
		  ./mode/User_Lvgl_Dashboard.c \
		  ./mode/Stopwatch_Mode.c \
		  ./mode/Settings_Mode.c


include $(LVGL_DIR)/lvgl/lvgl.mk
include $(LVGL_DIR)/lv_drivers/lv_drivers.mk

CSRCS +=$(LVGL_DIR)/mouse_cursor_icon.c 

OBJEXT ?= .o

AOBJS = $(ASRCS:.S=$(OBJEXT))
COBJS = $(CSRCS:.c=$(OBJEXT))

MAINOBJ = $(MAINSRC:.c=$(OBJEXT))

SRCS = $(ASRCS) $(CSRCS) $(MAINSRC)
OBJS = $(AOBJS) $(COBJS)

## MAINOBJ -> OBJFILES

all: default

%.o: %.c
	@$(CC)  $(CFLAGS) -c $< -o $@
	@echo "CC $<"
    
default: $(AOBJS) $(COBJS) $(MAINOBJ)
	$(CC) -o $(BIN) $(MAINOBJ) $(AOBJS) $(COBJS) $(LDFLAGS)

clean: 
	rm -f $(BIN) $(AOBJS) $(COBJS) $(MAINOBJ)

