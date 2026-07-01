#
#Makefile
#

export LD_LIBRARY_PATH=/opt/ivot/aarch64-ca53-linux-gnueabihf-8.4/lib

TARGET_ROOT=/home/$(USER)/filesys_novatek.nt9833x

CROSS_COMPILE = /opt/ivot/aarch64-ca53-linux-gnueabihf-8.4/bin/aarch64-ca53-linux-gnu-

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
INCDIR += -I$(TARGET_ROOT)/usr/include \
		  -I$(TARGET_ROOT)/usr/local/include/glib-2.0 \
		  -I$(TARGET_ROOT)/usr/local/lib/glib-2.0/include \
		  -I../

LDFLAGS = -Wl,--export-dynamic

LIBDIR = -L$(TARGET_ROOT)/usr/local/lib \
		 -L$(TARGET_ROOT)/usr/local/lib64 \
		 -L$(TARGET_ROOT)/usr/lib

LIBS = -lpthread -lglib-2.0 -lpcre -lffi -lgthread-2.0 -lz -lexpat


TARGET = app_watchdog
OBJS = app_watchdog.o app_wdt_ctrl.o

SRCS := $(OBJS:.o=.c)

.c.o:
	$(CC) -o $(@D)/$(@F) $(CFLAGS) $(INCDIR) $(MACRO) -c $(@D)/$(<F)

all :   $(TARGET)

$(TARGET) : $(OBJS)
	$(CC) -o $(TARGET) $(LIBDIR) $(OBJS) $(LIBS) $(LDFLAGS)
	#$(STRIP) $(TARGET)
	chmod 755 $(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

