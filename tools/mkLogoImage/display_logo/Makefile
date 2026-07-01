#
#Makefile
#

CROSS_COMPILE = powerpc-e300c3-linux-gnu-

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
TOPDIR=/nfsroot/NFDVR
TARGET_ROOT=/nfsroot

KERNEL_PATH ?= /home/parangi/ltib-mpc8315erdb-20080630/rpm/BUILD/linux
NFDVR		?= /nfsroot/NFDVR

LIBDIR += -L$(TARGET_ROOT)/usr/local/lib
LIBDIR += -L$(TARGET_ROOT)/usr/lib
LIBDIR += -L$(TOPDIR)/lib

INCDIR += -I$(KERNEL_PATH)/include \

TARGET =display_logo
OBJS = display_logo.o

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


