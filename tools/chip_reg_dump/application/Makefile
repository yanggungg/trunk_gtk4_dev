#
#Makefile
#

#CROSS_COMPILE = arm-none-linux-gnueabi-
CROSS_COMPILE = /home/sungho/opt/montavista/pro/devkit/arm/v5t_le/bin/arm_v5t_le-

AS      =$(CROSS_COMPILE)as
LD      =$(CROSS_COMPILE)ld
CC      =$(CROSS_COMPILE)gcc
CPP     =$(CC) -E
AR      =$(CROSS_COMPILE)ar
NM      =$(CROSS_COMPILE)nm
STRIP   =$(CROSS_COMPILE)strip
OBJDUMP =$(CROSS_COMPILE)objdump
RANLIB  =$(CROSS_COMPILE)ranlib

##################################################
TARGET_ROOT=/home/$USER/filesy_ipcam

KERNEL_PATH ?= /mnt/tmp/pakkhman/ipcam/dm368/rdk_41/Source/dvsdk_ipnctools/ipnc_psp_03_21_00_04/ti-davinci

#for glib
export PKG_CONFIG_PATH=/home/pakkhman/filesys_ipx/usr/local/lib/pkgconfig
export PKG_CONFIG_ROOT_PREFIX=/home/pakkhman/filesys_ipx

LIBDIR += -L$(TARGET_ROOT)/usr/local/lib
LIBDIR += -L$(TARGET_ROOT)/usr/lib
LIBDIR += -L$(TOPDIR)/lib

INCDIR += -I$(KERNEL_PATH)/include \

TARGET =app_dump
OBJS = app_dump.o

SRCS := $(OBJS:.o=.c)

.c.o:
	$(CC) -o $(@D)/$(@F) $(CFLAGS) $(INCDIR) $(MACRO) -c $(@D)/$(<F) `pkg-config --cflags glib-2.0 gobject-2.0`

all :   $(TARGET)

$(TARGET) : $(OBJS)
	$(CC) -o $(TARGET) $(LIBDIR) $(OBJS) $(LIBS) $(LDFLAGS) `pkg-config --libs glib-2.0 gobject-2.0`
	#$(STRIP) $(TARGET)
	chmod 755 $(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)


