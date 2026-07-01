#
#Makefile
#

CROSS_COMPILE = arm-hisiv200-linux-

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

TARGET =app_i2c_nvp191x
OBJS =app_i2c.o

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

