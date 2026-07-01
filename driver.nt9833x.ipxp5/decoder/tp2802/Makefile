# Comment/uncomment the following line to disable/enable debugging

PWD := $(shell pwd)
MVTOOL_PREFIX=arm-hisiv200-linux-
KERNELDIR ?= $(HOME)/works/anf4g/kernel_trunk

EXTRA_CFLAGS += -O2 -g
MAKE_ENV = ARCH=arm CROSS_COMPILE=$(MVTOOL_PREFIX) EXTERA_CFLAGS="$(EXTRA_CFLAGS)"

#TARGET = keypad.ko remocon.ko borad_pp.ko
obj-m := gpio_i2c_tp2802.o tp2802.o

modules:
	$(MAKE) -C $(KERNELDIR) M=`pwd` $(MAKE_ENV) KBUILD_EXTRA_SYMBOLS=`pwd`/../spi_ipx/Module.symvers modules

install:
#	cp *.ko ../	

clean:
	rm -f *.o *~ *.ko core .depend  *.cmd *.mod.c *.cmd *.symvers *.order
	rm -rf .tmp_versions .*.cmd

