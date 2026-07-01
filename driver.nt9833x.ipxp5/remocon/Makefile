# Comment/uncomment the following line to disable/enable debugging

PWD := $(shell pwd)
MVTOOL_PREFIX=/opt/ivot/arm-ca53-linux-gnueabihf-6.4/bin/arm-ca53-linux-gnueabihf-
KERNELDIR ?= $(HOME)/works/dev/NT9831x_SDK_release_v1.05.Release/BSP/linux-kernel

EXTRA_CFLAGS += -O2 -g -Wno-date-time
MAKE_ENV = ARCH=arm CROSS_COMPILE=$(MVTOOL_PREFIX) EXTERA_CFLAGS="$(EXTRA_CFLAGS)"
INC_FLAGS += -I$(KERNELDIR)/itx

#TARGET = keypad.ko remocon.ko borad_pp.ko
obj-m := remocon.o

modules:
#	$(MAKE) -C $(KERNELDIR) M=`pwd` $(MAKE_ENV) KBUILD_EXTRA_SYMBOLS=`pwd`/../spi_ipx/Module.symvers modules
	$(MAKE) -C $(KERNELDIR) M=`pwd` $(MAKE_ENV) $(INC_FLAGS) KBUILD_EXTRA_SYMBOLS=`pwd`/../board_pp/Module.symvers modules

install:
#	cp *.ko ../	

clean:
	rm -f *.o *~ *.ko core .depend  *.cmd *.mod.c *.cmd *.symvers *.order
	rm -rf .tmp_versions .*.cmd

