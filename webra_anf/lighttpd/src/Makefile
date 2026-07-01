include make.env
-include ../conf.mk

CC = arm-none-linux-gcc
FLAGS = -g -O2 -Wall
CONFIG = -DHAVE_CONFIG_H

TARGET_DIR = $(TARGET_ROOT)
WEB_TARGET_ROOT = $(TARGET_DIR)/NFDVR/webra
LIBTARGET_ROOT = $(TARGET_DIR)/usr/local
EXEPATH = ./..

LIBDIR = -L$(EXEPATH)/lib \
		 -L$(LIBTARGET_ROOT)/lib

LIBS =   -lglib-2.0 \
		 -lgobject-2.0 \
		 -lgmodule-2.0 -ldl \
		 -lgthread-2.0 \
		 -lm \
		 -lqDecoder

LIBS_NOFCGI = $(EXEPATH)/lib/non-fcgi/libqDecoder.a

#LIBS_ = $(EXEPATH)/lib/libqDecoder.a

		 #-liconv \
		     
INCLUDEDIR = -I$(EXEPATH)/include \
	     -I$(LIBTARGET_ROOT)/include/glib-2.0 \
	     -I$(LIBTARGET_ROOT)/lib/glib-2.0/include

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

all : webra_dbfile_upload.cgi $(PROT_H) $(TARGET) webra_findpw.fcgi 

$(TARGET): $(OBJS)
	$(CC) $(FLAGS) $(LIBDIR) $(LIBS) -lfcgi -o $@ $^ 
	chmod 755 $(TARGET)
	@cp -dR $(TARGET) ../htdocs/cgi-bin/
	@echo "TARGET_ROOT : $(TARGET_ROOT)"
	@echo "TARGET_VENDOR : {$(TARGET_VENDOR)}"
	@echo "TARGET_MODEL : $(TARGET_MODEL)"
	@echo "TARGET_FAMILY : $(TARGET_FAMILY)"

webra_dbfile_upload.cgi: webra_dbfile_upload.o
	$(CC) $(FLAGS) $(LIBDIR) $(LIBS_NOFCGI) -o $@ $^ $(LIBS_NOFCGI) 
	chmod 755 $@
	cp -dR $@ ../htdocs/cgi-bin/

webra_findpw.fcgi: webra_findpw.o webra_fcgi_app.o
	$(CC) $(FLAGS) $(LIBDIR) $(LIBS) -lfcgi -o $@ $^ 
	chmod 755 webra_findpw.fcgi
	@cp -dR -v webra_findpw.fcgi ../htdocs/

##Compile Module
.c.o: 
	$(CC) $(FLAGS) $(CONFIG) $(INCLUDEDIR) $(MACRO) -c -o $@ $<

$(PROT_H): ../../../src/include/nf_webra_def.h
	rm -rf *.o $(TARGET) $(PROT_H)
	cp $< ./$@ && sed -i -e 's/WEBBASE_/WEBSVR_/g' $@ 

clean :
	rm -rf *.o $(TARGET) $(PROT_H) webra_dbfile_upload.cgi webra_dbfile_download.cgi webra_findpw.fcgi

