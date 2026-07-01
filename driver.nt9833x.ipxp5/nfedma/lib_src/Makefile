#
# Makefile
#

CROSS_COMPILE=arm-none-linux-gnueabi-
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
TARGET = nfedma_test

TOPDIR = $(shell pwd)
TARGET_ROOT = /home/$(USER)/filesys_ipx
NFDVR = $(TARGET_ROOT)/NFDVR

MACRO = -D_REENTRANT -D_LIBC_REENTRANT 

#CFLAGS += -Wunused -Wall -O2 -fsigned-char -march=armv7-a -mtune=cortex-a8 -mfpu=neon -ftree-vectorize -mfloat-abi=softfp
CFLAGS = -g -fsigned-char \
		-W -Wall -Wconversion -Wno-unused 


LDFLAGS += -Wl,--export-dynamic

LIBDIR = -L$(TARGET_ROOT)/usr/lib 
			
#LIBDIR += -L$(TOOLCHAIN_ROOT)/opt/gtkdfb/lib

INCDIR = -I$(TOOLCHAIN_ROOT)/usr/include \
			-I$(TOOLCHAIN_ROOT)/usr/local/include \
			-I$(TOOLCHAIN_ROOT)/usr/include/glib-2.0 \
			-I$(TOOLCHAIN_ROOT)/usr/local/include/glib-2.0 \
			-I$(TOOLCHAIN_ROOT)/usr/lib/glib-2.0/include \
			-I$(TOOLCHAIN_ROOT)/usr/local/lib/glib-2.0/include \
			-I$(TOOLCHAIN_ROOT)/usr/include/libxml2 \
			-I$(TOOLCHAIN_ROOT)/usr/local/include/libxml2 


#$CROSS_COMPILE_PREFIX
#LD_LIBRARY_PATH=$(TARGET_ROOT)/opt/gtkdfb/lib:$(TARGET_ROOT)/lib:$(TARGET_ROOT)/usr/lib

#LIBS =	-lipx_vpss
LIBS = -lrt
#		-lipx_dispmux
#		-lnfso


OBJS = $(TOPDIR)/nfedma.o

SRCS := $(OBJS:.o=.c)

all :	$(TARGET) 

$(TARGET) : $(OBJS) $(SRCS) nfedma_test.c nfedma_test.o nfedma.h
	$(CC) -o $(TARGET) $(LIBDIR) $(OBJS) nfedma_test.o $(LIBS) $(LDFLAGS)
	$(CC) -shared -W1,-soname,libnfedma.so.0 -o libnfedma.so $(LIBDIR) $(OBJS) $(LIBS) $(LDFLAGS)
	#$(STRIP) $(TARGET)

.c.o:
	$(CC) -o $(@D)/$(@F) $(CFLAGS) $(INCDIR) $(MACRO) -c $(@D)/$(<F)

clean:
	rm -f $(OBJS) $(TARGET)

install:
	cp ./libnfedma.so $(NFDVR)/lib
	cp ./nfedma.h $(NFDVR)/lib/include
