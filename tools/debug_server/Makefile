#
#Makefile
#

#CROSS_COMPILE = arm_v5t_le-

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
LIBS = -lpthread -lgobject-2.0 -lglib-2.0 -lgthread-2.0 

TARGET = main
OBJS = main.o
INCDIR = -I/home/pakkhman/NFDVR/src/include\
			-I/usr/include/mysql
#LIBDIR = -L/home/pakkhman/NFDVR/gnulib
LIBDIR= -L/usr/lib/mysql -lmysqlclient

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


