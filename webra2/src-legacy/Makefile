SERVERPATH = ../nginx

include ../mk.conf
include $(HOST_PATH)/src/make.env

CC = $(CROSS)gcc
STRIP = $(CROSS)strip
FLAGS = -g -O2 -Wall
CONFIG = -DHAVE_CONFIG_H

LIBTARGET_PATH = $(TARGET_ROOT)/usr
LIBTARGET_LOCAL_PATH = $(TARGET_ROOT)/usr/local

LIBPATH = $(SERVERPATH)/lib
LIBDIR = -L$(LIBPATH) \
	 -L$(LIBTARGET_PATH)/lib \
	 -L$(LIBTARGET_LOCAL_PATH)/lib

LIBS =   -lglib-2.0 \
		 -lgobject-2.0 \
		 -lgmodule-2.0 -ldl \
		 -lgthread-2.0 \
		 -lm \
		 -lqdecoder -lqlibc

INCLUDEDIR = -I$(SERVERPATH)/include \
	     -I$(LIBTARGET_LOCAL_PATH)/include/glib-2.0 \
	     -I$(LIBTARGET_LOCAL_PATH)/lib/glib-2.0/include \
	     -I$(LIBTARGET_PATH)/include/glib-2.0 \
	     -I$(LIBTARGET_PATH)/lib/glib-2.0/include \
	     -I$(LIBTARGET_LOCAL_PATH)/include/glib-2.0 \
	     -I$(LIBTARGET_LOCAL_PATH)/lib/glib-2.0/include

OBJS = webra_fcgi.o \
	   webra_fcgi_app.o \
	   webra_live_app.o \
	   webra_playback_app.o \
	   webra_setup_cam_app.o \
	   webra_setup_disp_app.o \
	   webra_setup_sound_app.o \
	   webra_setup_storage_app.o \
	   webra_setup_sys_app.o \
	   webra_setup_rec_app.o \
	   webra_setup_usr_app.o \
	   webra_setup_net_app.o \
	   webra_setup_sensor_app.o

ifeq ($(TARGET_MODEL),)
  TARGET_MODEL = _SNF_0424
endif

ifeq ($(TARGET_VENDOR),)
  TARGET_VENDOR = ITX
endif

MACRO = -D$(TARGET_MODEL) -DVENDOR_$(TARGET_VENDOR)

PROT_H = webra_fcgi_def.h

TARGET = webra_fcgi.fcgi

INDEX_TARGET = index.fcgi

.PHONY: all

##Compile Module
.c.o:
	$(CC) $(FLAGS) $(CONFIG) $(INCLUDEDIR) $(MACRO) -c -o $@ $<

#all : $(PROT_H) webra_dbfile_upload.cgi $(TARGET) webra_findpw.fcgi
#all : webra_dbfile_upload.cgi $(TARGET)
all : $(PROT_H) $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(FLAGS) $(LIBDIR) $(LIBS) -lfcgi -o $@ $^
	$(STRIP) $@
	chmod 755 $(TARGET)
	@cp -dR -v $(TARGET) ../cgi-bin/
	@echo "TARGET_ROOT : $(TARGET_ROOT)"
	@echo "TARGET_VENDOR : {$(TARGET_VENDOR)}"
	@echo "TARGET_MODEL : $(TARGET_MODEL)"
	@echo "TARGET_FAMILY : $(TARGET_FAMILY)"

$(PROT_H): ../../src/include/nf_webra_def.h
	rm -rf *.o $(TARGET) $(PROT_H)
	cp $< ./$@ && sed -i -e 's/WEBBASE_/WEBSVR_/g' $@

clean :
	rm -rf *.o $(TARGET) $(PROT_H) webra_dbfile_upload.cgi webra_dbfile_download.cgi webra_findpw.fcgi

