CWD = $(shell /bin/pwd)

.PHONY: webra

all: cp-feature-file webra

cp-feature-file:
	cp $(CWD)/../api-webra/include/webra_feature.h $(CWD)/../client/webra/include

clean:
	@make -C webra clean

webra:
	@make -C webra

install:
	@make -C webra install 

webra-orig:

onvif:

