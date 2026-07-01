# Comment/uncomment the following line to disable/enable debugging

PWD := $(shell pwd)
MVTOOL_PREFIX=arm-none-linux-gnueabi-
KERNELDIR ?= $(HOME)/works/anf4g/kernel_trunk

EXTRA_CFLAGS += -O2 -g
MAKE_ENV = ARCH=arm CROSS_COMPILE=$(MVTOOL_PREFIX)


#EXTERA_CFLAGS="$(EXTRA_CFLAGS)"

TARGET = nfedma_drv.ko
obj-m := nfedma_drv.o

#spi_ipx-objs := ../pannel/keypad.o

.PHONY: modules install clean

default : modules

modules:
#	$(MAKE) -C $(KERNELDIR) M=$(PWD) $(MAKE_ENV) modules
	$(MAKE) -C $(KERNELDIR) M=`pwd` $(MAKE_ENV) modules

install:
	cp $(TARGET) ..
#	cp *.ko $(FSDIR)/home/root
#	cp *.ko ../	

clean:
	rm -f *.o *~ *.ko core .depend  *.cmd *.mod.c *.cmd *.symvers *.order
	rm -rf .tmp_versions .*.cmd

