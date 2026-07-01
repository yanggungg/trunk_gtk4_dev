include ../../mk.conf

CWD := $(shell /bin/pwd)

CC  = gcc

TARGET_CPU = $(shell uname -m)

ifeq ($(TARGET_CPU),x86_64)
	LOCAL_LIB=lib-$(TARGET_CPU)
else
	LOCAL_LIB=lib32
endif

FLAGS = -Wall -O3
HEADERDIR = -I$(WEBRA_PATH)/api-webra/include \
	    -I$(WEBRA_PATH)/nginx/include \
	    -I$(WEBRA_PATH)/host/include \
	    -I$(HOST_PATH)/src/include \
	    $(shell pkg-config --cflags glib-2.0 gio-2.0) \
	    -Iinclude

LIBS =
LIBDIR = -Llib

DEFINEFLAG = -D__WEBRA_API_DOCUMENT__ -D__ANY_MODEL__

LDFLAGS += $(LIBDIR) $(LIBS) $(shell pkg-config --libs glib-2.0 gio-2.0)
CFLAGS += $(HEADERDIR) $(FLAGS)

TARGET = api_doc

OBJS = src/api_doc.o \
	src/api_doc_api.o \
	src/api_doc_db.o \
	src/api_doc_fake_func.o

APIDIR = ../../api/src

.PHONY: unit_api.json

all: nf_sysdb.conf $(TARGET) unit_api.json

clean:
	rm -rf lib $(TARGET) $(OBJS) nf_sysdb.conf unit_api.json $(WEBRA_PATH)/api/unit_api.json

nf_sysdb.conf:
	@cp -a $(HOST_PATH)/data/nf_sysdb.conf .

unit_api.json:
	@sh make_api.sh
	install -d $(WEBRA_PATH)/cgi-bin
	cp unit_api.json $(WEBRA_PATH)/cgi-bin/unit_api.json

#Compile Module
.c.o:
	@echo -e "\033[33m [CC] $< -> $@\033[0m"
	$(CC) $(CFLAGS) $(DEFINEFLAG) -c -o $@ $< $(LDFLAGS)

$(TARGET): $(OBJS)
	@echo -e "\033[33m [LD] Linking $@\033[0m"
	$(CC) $(CFLAGS) $(DEFINEFLAG) -o $@ $^ $(LDFLAGS)

