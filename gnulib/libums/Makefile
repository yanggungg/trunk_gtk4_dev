#####################################################################
#
# [SMS/WAP/FAX/PHONE �߼� ���̺귯��] Library Makefile
#
# Low Level Makefile For Compatibility
#
#####################################################################

#################################################
# �����Ϸ� ����

# Complier
#	cc, gcc

##################################################

# CROSS_COMPILE = arm-none-linux-

# AS      =$(CROSS_COMPILE)as
# LD      =$(CROSS_COMPILE)ld
# CC      =$(CROSS_COMPILE)gcc
# CPP     =$(CC) -E
# AR      =$(CROSS_COMPILE)ar
# NM      =$(CROSS_COMPILE)nm
# STRIP   =$(CROSS_COMPILE)strip
# OBJDUMP =$(CROSS_COMPILE)objdump
# RANLIB	=$(CROSS_COMPILE)ranlib

CROSS_COMPILE = /opt/aarch64-ca53-linux-gnueabihf-8.4.01/bin/aarch64-ca53-linux-gnu

AS      =$(CROSS_COMPILE)-as
LD      =$(CROSS_COMPILE)-ld
CC      =$(CROSS_COMPILE)-gcc
CPP     =$(CC) -E
AR      =$(CROSS_COMPILE)-ar
NM      =$(CROSS_COMPILE)-nm
STRIP   =$(CROSS_COMPILE)-strip
OBJDUMP =$(CROSS_COMPILE)-objdump
RANLIB	=$(CROSS_COMPILE)-ranlib
#################################################


#################################################
# ���̺귯�� ���ɾ� �� �����Ϸ� �ɼ� ����

CFLAGS	= -c -g
#################################################

#################################################
# ���丮 ��� ����

SRCDIR	= ./src
OBJDIR	= ./obj
OUTDIR	= ./inc
#################################################

#################################################
# ��� ���� �� ���̺귯�� ���� ��� ����

INC	= -I./src/include
#################################################

#################################################
# ������

OBJS		= md5.o qfile.o qriostr.o tcpip.o timeutil.o util.o biz_socket.o biz_send.o biz_recv.o aes_core.o aes_cbc.o daou_aes.o

REAL_OBJS	= $(OBJDIR)/md5.o $(OBJDIR)/qfile.o $(OBJDIR)/qriostr.o $(OBJDIR)/tcpip.o \
			$(OBJDIR)/timeutil.o $(OBJDIR)/util.o \
			$(OBJDIR)/biz_socket.o $(OBJDIR)/biz_send.o $(OBJDIR)/biz_recv.o $(OBJDIR)/aes_core.o $(OBJDIR)/aes_cbc.o $(OBJDIR)/daou_aes.o


all : libums.a

libums.a : $(OBJS)
	$(AR) rcv $(OUTDIR)/libums.a $(REAL_OBJS)


md5.o :
	$(CC) $(CFLAGS) $(INC) $(SRCDIR)/md5.c -o $(OBJDIR)/md5.o
qfile.o :
	$(CC) $(CFLAGS) $(INC) $(SRCDIR)/qfile.c -o $(OBJDIR)/qfile.o
qriostr.o :
	$(CC) $(CFLAGS) $(INC) $(SRCDIR)/qriostr.c -o $(OBJDIR)/qriostr.o
tcpip.o :
	$(CC) $(CFLAGS) $(INC) $(SRCDIR)/tcpip.c -o $(OBJDIR)/tcpip.o
timeutil.o :
	$(CC) $(CFLAGS) $(INC) $(SRCDIR)/timeutil.c -o $(OBJDIR)/timeutil.o
util.o :
	$(CC) $(CFLAGS) $(INC) $(SRCDIR)/util.c -o $(OBJDIR)/util.o
biz_socket.o :
	$(CC) $(CFLAGS) $(INC) $(SRCDIR)/biz_socket.c -o $(OBJDIR)/biz_socket.o
biz_send.o :
	$(CC) $(CFLAGS) $(INC) $(SRCDIR)/biz_send.c -o $(OBJDIR)/biz_send.o
biz_recv.o :
	$(CC) $(CFLAGS) $(INC) $(SRCDIR)/biz_recv.c -o $(OBJDIR)/biz_recv.o
aes_core.o:
	$(CC) $(CFLAGS) $(INC) $(SRCDIR)/aes_core.c -o $(OBJDIR)/aes_core.o
aes_cbc.o:
	$(CC) $(CFLAGS) $(INC) $(SRCDIR)/aes_cbc.c -o $(OBJDIR)/aes_cbc.o
daou_aes.o:
	$(CC) $(CFLAGS) $(INC) $(SRCDIR)/daou_aes.c -o $(OBJDIR)/daou_aes.o

clean :
	rm -rf $(OBJDIR)/*.o $(OUTDIR)/*
#################################################
