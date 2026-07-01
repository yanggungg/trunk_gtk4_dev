#
# Makefile
#

#CROSS_COMPILE = arm_920t_le-
#CROSS_COMPILE = powerpc-linux-gnu-
#CROSS_COMPILE = arm-hisiv200-linux-
CROSS_COMPILE = /opt/aarch64-ca53-linux-gnueabihf-8.4.01/bin/aarch64-ca53-linux-gnu-

AS      =$(CROSS_COMPILE)as
LD      =$(CROSS_COMPILE)ld
CC      =$(CROSS_COMPILE)gcc
CPP     =$(CC) -E
AR      =$(CROSS_COMPILE)ar
NM      =$(CROSS_COMPILE)nm
STRIP   =$(CROSS_COMPILE)strip
OBJDUMP =$(CROSS_COMPILE)objdump
RANLIB	=$(CROSS_COMPILE)ranlib

##################################################

TOPDIR = $(shell pwd)
MACRO = -D_REENTRANT -D_LIBC_REENTRANT 
CFLAGS  += -Wall -O2 -fsigned-char -I./
TARGET = gsocket
LIBS =
OBJS = 	gtime.o gsocket.o

SRCS := $(OBJS:.o=.c)

export LD_LIBRARY_PATH=/opt/aarch64-ca53-linux-gnueabihf-8.4.01/lib

all :	$(TARGET)

$(TARGET) : $(OBJS)
	$(AR) rs libgsocket.a $(OBJS)

.c.o:
	$(CC) -o $(@D)/$(@F) $(CFLAGS) $(INCDIR) $(MACRO) -c $(@D)/$(<F)

clean:
	rm -f $(OBJS) $(TARGET)


