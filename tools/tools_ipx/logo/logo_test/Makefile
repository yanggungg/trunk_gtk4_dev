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
TARGET_ROOT=/home/$USER/filesys_ipx

#KERNEL_PATH ?= /home/pakkhman/ipx/ipx_kernel_psp_04_09
KERNEL_PATH ?= /home/pakkhman/ipx/ipx_kernel_trunk
NFDVR		?= /home/$USER/filesys_ipx/NFDVR

LIBDIR += -L$(TARGET_ROOT)/usr/local/lib
LIBDIR += -L$(TARGET_ROOT)/usr/lib
LIBDIR += -L$(TOPDIR)/lib

INCDIR += -I$(KERNEL_PATH)/include \
			-I$(KERNEL_PATH)/arch/arm/include

TARGET = logo_ipx
OBJS = logo_ipx.o

SRCS := $(OBJS:.o=.c)

.c.o:
#	$(CC) -o $(@D)/$(@F) $(CFLAGS) $(INCDIR) $(MACRO) -c $(@D)/$(<F) `pkg-config --cflags glib-2.0 gobject-2.0`
	$(CC) -o $(@D)/$(@F) $(CFLAGS) $(INCDIR) $(MACRO) -c $(@D)/$(<F) `pkg-config --cflags glib-2.0 gobject-2.0`

all :   $(TARGET)

$(TARGET) : $(OBJS)
	$(CC) -o $(TARGET) $(LIBDIR) $(OBJS) $(LIBS) $(LDFLAGS) `pkg-config --libs glib-2.0 gobject-2.0`
	#$(STRIP) $(TARGET)
	chmod 755 $(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)


