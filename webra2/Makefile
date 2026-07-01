CWD := $(shell /bin/pwd)

include $(CWD)/../webra/make.env

.PHONY: host client cgi api web web-grunt activex $(BPLAYER) language appcache logo release webra1 install install-client tags

ifdef DIST
  HTDOCS_TARGET=web/dist
else
  HTDOCS_TARGET=web/app
endif

BPLAYER=$(PWD)/../webra/htdocs/bplayer.zip

#all: api client web-grunt web language appcache
all: api client web-grunt web sbin/x11vnc made webra1

host:
	@echo -e "\033[32m WEBRA host make.\033[0m"
	@make -C ../src

hostclean:
	@make -C host clean

client:
	@echo -e "\033[32m WEBRA Client make.\033[0m"
	@make -C client
	@make -C client install
	rm -f made

webra1:
	if [ ! -d "../webra1"  ]; \
	then \
		echo -e "\033[31m WEBRA webra1 directory not exists\033[0m"; \
	else \
		echo -e "\033[32m WEBRA webra1 cgi make.\033[0m"; \
		make -C ../webra1/src; \
		cp -av ../webra1/src/webra_fcgi.fcgi ./cgi-bin/ ;  \
		echo -e "\033[32m WEBRA CGI make.\033[0m" ; \
		make -C src; \
	fi

made: make_webra.sh
	@echo -e "\033[32m WEBRA activex link.\033[0m"
	./make_webra.sh $(TARGET_MODEL) $(TARGET_VENDOR)
	./make_css.sh

api: $(API_TOOL)
	install -d ./cgi-bin
	install -d ./cgi-bin/api
	make -C api-webra

install-client: client
	@make -C client install

clean:
	@make -C host clean
	@make -C client clean
	@make -C src clean
	@make -C tools/api_doc clean
	@make -C tools/multi_lang clean
	@make -C web clean
	@rm -rf cgi-bin/api
	rm -f $(BPLAYER)

language:
	@echo -e "\033[32m WEBRA LANGUAGE make.\033[0m"
	@make -C tools/multi_lang
	@make -C tools/multi_lang install

appcache:
	@echo -e "\033[32m WEBRA APPCACHE make.\033[0m"
	@./make_appcache.sh
	@mv webra.appcache htdocs

web:
	@echo -e "\033[32m WEBRA Web Document make2.\033[0m"
	rm -f htdocs
	ln -sfv $(HTDOCS_TARGET) htdocs
	make activex
	make language
	make appcache
	make bplayer

activex:
	@echo -e "\033[32m Copying activex from host.\033[0m"
	@cp -v $(PWD)/../data/activex/*.json htdocs/activex
	rsync -vrltodzP $(PWD)/../data/activex/WebViewer/ --exclude "\*svn\*" htdocs/activex/activex
	#rsync -vrltodzP $(PWD)/../data/activex/RegTrustsite/ --exclude "\*svn\*"  htdocs/activex/regtrustsite
	# #rsync -azP $(PWD)/../data/activex/WebViewer/ --exclude "\*svn\*" htdocs/activex/activex
	#rsync -azP $(PWD)/../data/activex/RegTrustsite/ --exclude "\*svn\*"  htdocs/activex/regtrustsite

bplayer:
	@echo -e "\033[32m Copying BackupPlayer from host.\033[0m"
	./make_bplayer.sh $(TARGET_MODEL) $(TARGET_VENDOR)
# zip -rjv $(BPLAYER) $(PWD)/../data/bplayer -x \*svn\*

logo:
	@echo -e "\033[32m Copying logo file.\033[0m"
	@cp -v $(PWD)/$(WEBRA_LOGO_IMAGE) htdocs/img/logo.png
	@cp -v $(PWD)/$(WEBRA_LOGIN_LOGO_IMAGE) htdocs/img/logo_login.png

web-grunt:
ifdef DIST
	@echo -e "\033[32m WEBRA Web Document make.\033[0m"
	@make -C web
endif

sbin/x11vnc: tools/debug/x11vnc
	@echo -e "\033[32m copy $< to $@. \033[0m"
	cp $< $@

release:
	make clean
	make

sprite:
	@echo -e "\033[32m RUN Compass Image Sprites.\033[0m"
	@make -C tools/sprites

install: install-client
	@./install.sh $(DESTDIR)

tags: 
	rm -f cscope.files tags cscope.out > /dev/null
	find -L $(CWD)/ \( -name .svn -o -name CVS \) -prune -o \
	  \( \
	  -name '*.[ch]' -o \
	  -name '*.[ch]pp' -o \
	  -name '*.[CH]PP' -o \
	  -name '*.[CcHhSsMm]' \
	  \) \
	  -print > cscope.files
	find -L $(CWD)/../src \( -name .svn -o -name CVS \) -prune -o \
	  \( \
	  -name '*.[ch]' -o \
	  -name '*.[ch]pp' \
	  \) \
	  -print >> cscope.files
	cscope -U -b -i cscope.files
	ctags -L cscope.files

