#
# Makefile
#

#CROSS_COMPILE = powerpc-linux-gnu-
#CROSS_COMPILE = 
#CROSS_COMPILE = arm-hisiv400-linux-
CROSS_COMPILE = /opt/aarch64-ca53-linux-gnueabihf-8.4.01/bin/aarch64-ca53-linux-gnu-

AS      = $(CROSS_COMPILE)as
LD      = $(CROSS_COMPILE)ld
CC      = $(CROSS_COMPILE)gcc
CPP     = $(CC) -E
AR      = $(CROSS_COMPILE)ar
NM      = $(CROSS_COMPILE)nm
STRIP   = $(CROSS_COMPILE)strip
OBJDUMP = $(CROSS_COMPILE)objdump
RANLIB	= $(CROSS_COMPILE)ranlib

TOPDIR	= $(shell pwd)
MACRO	= -D_REENTRANT -D_LIBC_REENTRANT 
CFLAGS	= -W -Wall -O1 -fsigned-char -Wno-unused-parameter
#LDFLAGS	= -Wl,--export-dynamic -Wl,-rpath-link=/usr/local/lib -Wl,-rpath-link=/usr/v269rnpatch/usr/local/920t_le/lib/gcc/arm-linux/3.4.4
#LDFLAGS	= --export-dynamic -Wl 
LDFLAGS	=  
LIBS 	= -lpthread -lunp
LIBDIR	= -L./ -L../
INCDIR	= -I./ -I../include

TARGET1 = jbshell
TARGET2 = proxy_svr
TARGET0_LIB = libproxy_cli.a

OBJS0_LIB = proxy_cli.o
OBJS1 =	jbshell.o proxy_cli.o
OBJS2 =	proxy_cli.o proxy_svr.o

export LD_LIBRARY_PATH=/opt/aarch64-ca53-linux-gnueabihf-8.4.01/lib

all :	$(TARGET1) $(TARGET2) $(TARGET0_LIB)

$(TARGET0_LIB) : $(OBJS0_LIB)
	ar rv ${TARGET0_LIB} $?
	${RANLIB} ${TARGET0_LIB}
 
$(TARGET1) : $(OBJS1)
	$(CC) -o $(TARGET1) $(OBJS1) $(LIBDIR) $(LIBS) $(LDFLAGS)
	chmod 755 $(TARGET1)	

$(TARGET2) : $(OBJS2)
	$(CC) -o $(TARGET2) $(OBJS2) $(LIBDIR) $(LIBS) $(LDFLAGS)
	chmod 755 $(TARGET2)	


.c.o:
	$(CC) -o $(@D)/$(@F) $(CFLAGS) $(INCDIR) $(MACRO) -c $(@D)/$(<F)

clean:
	rm -f $(TARGET0_LIB)
	rm -f $(OBJS1) $(TARGET1)
	rm -f $(OBJS2) $(TARGET2)
	
