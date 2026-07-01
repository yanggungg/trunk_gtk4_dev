# Comment/uncomment the following line to disable/enable debugging

PWD := $(shell pwd)
MVTOOL_PREFIX=/opt/aarch64-ca53-linux-gnueabihf-8.4.01/bin/aarch64-ca53-linux-gnu-
#KERNELDIR ?= $(HOME)/works/dev/NT9832x/NT9832X_1.02.020.qpx/BSP/linux-kernel
KERNELDIR ?= /home/$(USER)/bsp/v3.02.109.ipxm5/BSP/linux-kernel

EXTRA_CFLAGS += -O2 -g -Wno-date-time
MAKE_ENV = ARCH=arm64 CROSS_COMPILE=$(MVTOOL_PREFIX) EXTERA_CFLAGS="$(EXTRA_CFLAGS)"
INC_FLAGS += -I$(KERNELDIR)/itx

export LD_LIBRARY_PATH=/opt/aarch64-ca53-linux-gnueabihf-8.4.01/lib

obj-m := es8311.o

modules:
#	$(MAKE) -C $(KERNELDIR) M=`pwd` $(MAKE_ENV) KBUILD_EXTRA_SYMBOLS=`pwd`/../spi_ipx/Module.symvers modules
	$(MAKE) -C $(KERNELDIR) M=`pwd` $(MAKE_ENV) $(INC_FLAGS)

install:
#	cp *.ko ../	

clean:
	rm -f *.o *~ *.ko core .depend  *.cmd *.mod.c *.cmd *.symvers *.order
	rm -rf .tmp_versions .*.cmd

