# Comment/uncomment the following line to disable/enable debugging

PWD := $(shell pwd)
MVTOOL_PREFIX=arm-none-linux-gnueabi-
KERNELDIR ?= /mnt/tmp/pakkhman/ipx/ipx_kernel_psp_04_12
#KERNELDIR ?= /mnt/tmp/pakkhman/ipxve/kernel_trunk

EXTRA_CFLAGS += -O2 -g
MAKE_ENV = ARCH=arm CROSS_COMPILE=$(MVTOOL_PREFIX) EXTERA_CFLAGS="$(EXTRA_CFLAGS)"

obj-m := chipdump.o

modules:
#	$(MAKE) -C $(KERNELDIR) M=`pwd` $(MAKE_ENV) KBUILD_EXTRA_SYMBOLS=`pwd`/../spi_ipx/Module.symvers modules
	$(MAKE) -C $(KERNELDIR) M=`pwd` $(MAKE_ENV)

install:
#	cp *.ko ../	

clean:
	rm -f *.o *~ *.ko core .depend  *.cmd *.mod.c *.cmd *.symvers *.order
	rm -rf .tmp_versions .*.cmd

