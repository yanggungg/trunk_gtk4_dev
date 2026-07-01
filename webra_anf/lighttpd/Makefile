include ../../src/make.env
-include conf.mk

#################
# default config (don't modify, can be override using conf.mk
DEV_ROOT?=$(TARGET_ROOT)
HOST_DIR?=NFDVR
DEV_HOST_DIR?=$(HOST_DIR)
WEBDEV_DIR?=webra_anf
WEBRA_DIR?=webra_anf
#################
# init
HOST_PATH=$(TARGET_ROOT)/$(HOST_DIR)
DEV_HOST_PATH=$(DEV_ROOT)/$(DEV_HOST_DIR)
WEBDEV_PATH=$(DEV_HOST_PATH)/$(WEBDEV_DIR)
WEBRA_PATH=$(HOST_PATH)/$(WEBRA_DIR)
#################

SHELL=/bin/bash

TARGET_MODEL?=IPX
TARGET_VENDOR?=ITX
TARGET_ROOT?=

PWD:=$(shell pwd)

BPLAYER=$(PWD)/htdocs/bplayer.zip

all: fcgi activex language $(BPLAYER) made

fcgi:
	make -C src

activex:
	@echo -e "\033[93mCopying activex from host\033[39m"
	@cp -v $(PWD)/../../data/activex/*.json htdocs/activex
	rsync -rltodzP $(PWD)/../../data/activex/WebViewer/ --exclude "\*svn\*" htdocs/activex/activex
	rsync -rltodzP $(PWD)/../../data/activex/RegTrustsite/ --exclude "\*svn\*"  htdocs/activex/regtrustsite
	#rsync -azP $(PWD)/../../data/activex/WebViewer/ --exclude "\*svn\*" htdocs/activex/activex
	#rsync -azP $(PWD)/../../data/activex/RegTrustsite/ --exclude "\*svn\*"  htdocs/activex/regtrustsite

language:
	make -C tools/language

$(BPLAYER):
	zip -rjv $(BPLAYER) $(PWD)/../../data/bplayer -x \*svn\*

made: make_webra.sh
	./make_webra.sh $(TARGET_MODEL) $(TARGET_VENDOR)

clean:
	make -C src clean
	make -C tools/language clean
	rm -f $(BPLAYER)
	rm -f made

install: all
	@echo -e "Copying webra to \033[36m$(WEBDEV_PATH)\033[39m"
	install -d $(WEBDEV_PATH)/lighttpd
	rsync -azP htdocs/ $(WEBDEV_PATH)/lighttpd/htdocs/
	rsync -azP lib/ $(WEBDEV_PATH)/lighttpd/lib/
	rsync -azP sbin/ $(WEBDEV_PATH)/lighttpd/sbin/

release: all
	@echo -e "Releasing webra to \033[36m$(WEBRA_PATH)\033[39m"
	cp -dR ../lighttpd $(WEBRA_PATH)/

