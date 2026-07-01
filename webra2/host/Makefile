include ../mk.conf
include $(WEBRA_PATH)/make.env

include Makefile.inc

.PHONY: all clean

all:
	make -C $(HOST_PATH)/src


clean:
	@echo -e "\033[33mClean webra host files.\033[0m"
	rm -rf $(OBJS_WEBRA)
	rm -rf $(OBJS_WEBRA_API)
	@echo -e "\033[33mhost files are removed.\033[0m"

