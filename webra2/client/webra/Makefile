include ../../make.env
include ../../mk.conf

export LD_LIBRARY_PATH=/opt/ivot/aarch64-ca53-linux-gnueabihf-8.4/lib

CWD := $(shell /bin/pwd)

# CROSS   ?= arm-none-linux-
CROSS = /opt/aarch64-ca53-linux-gnueabihf-8.4.01/bin/aarch64-ca53-linux-gnu-

AS      =$(CROSS)as
LD      =$(CROSS)ld
CC      =$(CROSS)gcc
CPP     =$(CROSS) -E
AR      =$(CROSS)ar
NM      =$(CROSS)nm
STRIP   =$(CROSS)strip
OBJDUMP =$(CROSS)objdump
RANLIB	=$(CROSS)ranlib

FLAGS = -Wall -O3

HEADERDIR = -Iinclude \
	-I../../nginx/include \
	-I$(TARGET_ROOT)/usr/include \
	-I$(TARGET_ROOT)/usr/local/include \
	-I$(TARGET_ROOT)/usr/local/include/glib-2.0 \
	-I$(TARGET_ROOT)/usr/local/lib/glib-2.0/include

LIBDIR = -L../../nginx/lib \
	-L$(TARGET_ROOT)/usr/lib \
	-L$(TARGET_ROOT)/usr/local/lib \
	-L$(TARGET_ROOT)/usr/local/lib64

LIBS = -lfcgi \
	-lglib-2.0 \
	-lpcre \
	-lffi \
	-lz \
	-lqdecoder \
	-lqlibc \
	-ljansson \
	-lpthread
	# -lzlog

LIBSFLAG = -Wl,-rpath=$(TARGET_ROOT)/usr/lib \
	-Wl,-rpath-link=$(TARGET_ROOT)/usr/lib \
	-Wl,-rpath=$(TARGET_ROOT)/usr/local/lib \
	-Wl,-rpath-link=$(TARGET_ROOT)/usr/local/lib \
	-Wl,-rpath=$(TARGET_ROOT)/usr/local/lib64 \
	-Wl,-rpath-link=$(TARGET_ROOT)/usr/local/lib64

TARGET = webra.fcgi

OBJS = src/webra_client.o \
	src/webra_client_log.o \
	src/webra_client_socket.o \
	src/webra_client_fcgi.o \
	src/webra_client_api.o \
	src/webra_client_unit_api.o \
	src/webra_client_db.o \
	src/webra_client_json.o \
	src/webra_client_return.o

ifeq ($(JANSSON_WRAP),1)
OBJS += src/webra_client_json_wrap.o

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

CFLAGS = -D$(TARGET_MODEL)

.PHONY: all clean clean-tags tags

all: $(TARGET)

clean: clean-tags
	@echo -e "\033[33mClean webra client files.\033[0m"
	@rm -rfv $(TARGET) $(OBJS)
	@rm -rfv $(WEBRA_PATH)/cgi-bin/$(TARGET)
	@echo -e "\033[33mClient files are removed.\033[0m"

clean-tags:
	rm -f cscope.files > /dev/null
	rm -f tags 2> /dev/null
	rm -f cscope.out 2> /dev/null

install: $(TARGET)
	install -d $(WEBRA_PATH)/cgi-bin
	cp -a $(TARGET) $(WEBRA_PATH)/cgi-bin

#Compile Module
.c.o:
	@echo -e "\033[33m [CC] $< -> $@\033[0m"
	$(CC) $(FLAGS) $(CFLAGS) $(HEADERDIR) $(LIBDIR) $(LIBS) -c -o $@ $<

$(TARGET): $(OBJS)
	@echo -e "\033[33m [LD] Linking $@\033[0m"
	$(CC) $(FLAGS) $(CFLAGS) $(HEADERDIR) $(LIBDIR) $(LIBS) -o $@ $^
	@echo -e "\033[32m WEBRA Client Build complate.\033[0m"
	@echo -e "\033[32m - TARGET  : $(TARGET_MODEL)\033[0m"
	@echo -e "\033[32m - VENDOR  : $(TARGET_VENDOR)\033[0m"
	@echo -e "\033[32m - CHIPSET : $(TARGET_BOARD)\033[0m"

#### Make tags
tags: cscope.files
	cscope -U -b -i cscope.files
	ctags -L cscope.files

cscope.files:
	echo "Rebuild files list in [$(CWD)]..."
	find -L $(CWD) \( -name .svn -o -name CVS \) -prune -o \
	  \( \
	  -name '*.[ch]pp' -o \
	  -name '*.[CH]PP' -o \
	  -name '*.[CcHhSsMm]' \
	  \) \
	  -print > cscope.files

