include ../src/make.env
-include mk.conf

#################
# default config (don't modify, can be override using mk.conf
DEV_ROOT?=$(TARGET_ROOT)
WEBRA_DIR?=webra_ipx
HOST_PATH?=$(TARGET_ROOT)/$(HOST_DIR)
#################
# init
WEBRA_PATH=$(HOST_PATH)/$(WEBRA_DIR)
#################

SHELL=/bin/bash

TARGET_MODEL?=IPX
TARGET_VENDOR?=ITX
TARGET_ROOT?=

PWD:=$(shell pwd)

BPLAYER=$(PWD)/htdocs/bplayer.zip

.PHONY: all clean fcgi host tags

all: fcgi activex language $(BPLAYER) made

fcgi:
	make -C src

activex:
	@echo -e "\033[93mCopying activex from host\033[39m"
	@cp -v $(PWD)/../data/activex/*.json htdocs/activex
	rsync -vrltodzP $(PWD)/../data/activex/WebViewer/ --exclude "\*svn\*" htdocs/activex/activex
	rsync -vrltodzP $(PWD)/../data/activex/RegTrustsite/ --exclude "\*svn\*"  htdocs/activex/regtrustsite
	#rsync -azP $(PWD)/../data/activex/WebViewer/ --exclude "\*svn\*" htdocs/activex/activex
	#rsync -azP $(PWD)/../data/activex/RegTrustsite/ --exclude "\*svn\*"  htdocs/activex/regtrustsite

language:
	make -C tools/language

$(BPLAYER):
	zip -rjv $(BPLAYER) $(PWD)/../data/bplayer -x \*svn\*

made: make_webra.sh
	./make_webra.sh $(TARGET_MODEL) $(TARGET_VENDOR)

clean:
	make -C src clean
	make -C tools/language clean
	rm -f $(BPLAYER)
	rm -f made

install: all

release: nfhost all

host:
	make -C host

host-clean:
	make -C host clean

tags: 
	rm -f cscope.files tags cscope.out > /dev/null
	find -L . \( -name .svn -o -name CVS \) -prune -o \
	  \( \
	  -name '*.[ch]' -o \
	  -name '*.[ch]pp' -o \
	  -name '*.[CH]PP' -o \
	  -name '*.[CcHhSsMm]' -o \
	  -name '*.htm' -o -name '*.html' -o \
	  -name '*.js' -o \
	  -name '*.java' \
	  \) \
	  -print > cscope.files
	find -L ../src \( -name .svn -o -name CVS \) -prune -o \
	  \( \
	  -name '*.[ch]' -o \
	  -name '*.[ch]pp' \
	  \) \
	  -print >> cscope.files
	cscope -U -b -i cscope.files
	ctags -L cscope.files


