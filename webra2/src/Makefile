SERVERPATH = ../nginx

-include ../mk.conf
-include $(HOST_PATH)/src/make.env
export LD_LIBRARY_PATH=/opt/aarch64-ca53-linux-gnueabihf-8.4.01/lib

# CC = $(CROSS)gcc
CC = /opt/aarch64-ca53-linux-gnueabihf-8.4.01/bin/aarch64-ca53-linux-gnu-gcc
FLAGS = -g -O2 -Wall
CONFIG = -DHAVE_CONFIG_H

LIBTARGET_PATH = $(TARGET_ROOT)/usr
LIBTARGET_LOCAL_PATH = $(TARGET_ROOT)/usr/local

WEBRA1_PATH = $(HOST_PATH)/webra1

LIBPATH = $(SERVERPATH)/lib
LIBDIR = -L$(LIBPATH) \
	 -L$(LIBTARGET_PATH)/lib \
	 -L$(LIBTARGET_LOCAL_PATH)/lib \
	 -L$(LIBTARGET_LOCAL_PATH)/lib64

LIBS =   -lglib-2.0 \
	 -lgobject-2.0 \
	 -lgmodule-2.0 -ldl \
	 -lgthread-2.0 \
	 -lm \
	 -lpcre \
	 -lffi \
	 -lqdecoder -lqlibc -ljansson

LIBSFLAG = -Wl,-rpath=$(TARGET_ROOT)/usr/lib \
	-Wl,-rpath-link=$(TARGET_ROOT)/usr/lib \
	-Wl,-rpath=$(TARGET_ROOT)/usr/local/lib \
	-Wl,-rpath-link=$(TARGET_ROOT)/usr/local/lib \
	-Wl,-rpath=$(TARGET_ROOT)/usr/local/lib64 \
	-Wl,-rpath-link=$(TARGET_ROOT)/usr/local/lib64

INCLUDEDIR = -I$(SERVERPATH)/include \
		 -I$(LIBTARGET_LOCAL_PATH)/include \
	     -I$(LIBTARGET_LOCAL_PATH)/include/glib-2.0 \
	     -I$(LIBTARGET_LOCAL_PATH)/lib/glib-2.0/include \
	     -I$(LIBTARGET_PATH)/include/ \
	     -I$(LIBTARGET_PATH)/include/glib-2.0 \
	     -I$(LIBTARGET_PATH)/lib/glib-2.0/include \
	     -I../client/webra/include

ifeq ($(JANSSON_WRAP),1)
FLAGS += -D__JANSSON_WRAP__ \
				 -Wl,-wrap,json_loads \
				 -Wl,-wrap,json_delete \
				 -Wl,-wrap,json_real \
				 -Wl,-wrap,json_true \
				 -Wl,-wrap,json_false \
				 -Wl,-wrap,json_null \
				 -Wl,-wrap,json_object \
				 -Wl,-wrap,json_array \
				 -Wl,-wrap,json_string \
				 -Wl,-wrap,json_string_nocheck \
				 -Wl,-wrap,json_integer
endif

.PHONY: all

##Compile Module
.c.o:
	cp $(WEBRA1_PATH)/src/*.h .
	sed -i -e 's/#error/#warning/g' *.h
	$(CC) $(FLAGS) $(CONFIG) $(INCLUDEDIR) $(MACRO) -c -o $@ $<

#all : upload.fcgi jpeg.fcgi session.fcgi auth.fcgi
#all : upload.fcgi jpeg.fcgi session.fcgi
all : upload.fcgi jpeg.fcgi

upload.fcgi: upload.o
	$(CC) $(FLAGS) $(INCLUDEDIR) $(LIBDIR) $(LIBS) -lfcgi -o $@ $^
	chmod 755 $@
	cp -dR -v $@ ../cgi-bin/

jpeg.fcgi: jpeg.o
	$(CC) $(FLAGS) $(INCLUDEDIR) $(LIBDIR) $(LIBS) -lfcgi -o $@ $^
	@cp -a -v $@ ../cgi-bin

session.fcgi: session.o logger.o
	$(CC) $(FLAGS) $(INCLUDEDIR) $(LIBDIR) $(LIBS) -lfcgi -lssl -lcrypto -o $@ $^ ../client/webra/src/webra_client_socket.o
	@cp -a -v $@ ../cgi-bin

auth.fcgi: auth.o logger.o
	$(CC) $(FLAGS) $(INCLUDEDIR) $(LIBDIR) $(LIBS) -lfcgi -o $@ $^
	@cp -a -v $@ ../cgi-bin

clean :
	rm -rf *.o upload.fcgi jpeg.fcgi

