#
#Makefile
#

CROSS_COMPILE = arm-none-linux-gnueabi-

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
TARGET_ROOT=/home/pakkhman/filesys_ipx

KERNEL_PATH ?= /home/pakkhman/ipx/ipx_kernel_psp_04_12
NFDVR		?= /home/$USER/filesys_ipx/NFDVR

LIBDIR = -L$(TARGET_ROOT)/usr/lib
LIBDIR += -L$(TARGET_ROOT)/usr/local/lib
#LIBDIR = -L/usr/lib
#LIBDIR += -L/usr/local/lib
#LIBDIR += -L/usr/lib

LIBS = -ldl -lz -lm -lasound

INCDIR += -I$(KERNEL_PATH)/include \
			-I/home/pakkhman/filesys_ipx/usr/include \
			-I/home/pakkhman/ipx/ipx_kernel_psp_04_12/arch/arm/include
#			-I../usr/include \


TARGET =watchdog
OBJS = watchdog.o

SRCS := $(OBJS:.o=.c)

.c.o:
	$(CC) -o $(@D)/$(@F) $(CFLAGS) $(INCDIR) $(LIBDIR) $(MACRO) -c $(@D)/$(<F) `pkg-config --cflags glib-2.0 gobject-2.0`

all :   $(TARGET)

$(TARGET) : $(OBJS)
	$(CC) -o $(TARGET) $(LIBDIR) $(OBJS) $(LIBS) $(LDFLAGS) `pkg-config --libs glib-2.0 gobject-2.0`
	#$(STRIP) $(TARGET)
	chmod 755 $(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)


