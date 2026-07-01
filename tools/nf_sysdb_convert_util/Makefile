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

TARGET = nf_sysdb_convert
OBJS = main.o nf_sysdb_struct_parser.o nf_sysdb_table_parser.o

SRCS := $(OBJS:.o=.c)

.c.o:
	$(CC) -o $(@D)/$(@F) $(CFLAGS) $(INCDIR) $(MACRO) -c $(@D)/$(<F) `pkg-config --cflags glib-2.0 gobject-2.0`

all :   $(TARGET)

$(TARGET) : $(OBJS)
	$(CC) -o $(TARGET) $(LIBDIR) $(OBJS) $(LIBS) $(LDFLAGS) `pkg-config --libs glib-2.0 gobject-2.0`
	#$(STRIP) $(TARGET)
	chmod 755 $(TARGET)
	rm -rf ./*.o
clean:
	rm -f $(OBJS) $(TARGET)
	rm nf_sysdb_convert*.h


