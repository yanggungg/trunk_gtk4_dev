# Comment/uncomment the following line to disable/enable debugging

export LD_LIBRARY_PATH=/opt/ivot/aarch64-ca53-linux-gnueabihf-8.4/usr/local/lib

PWD := $(shell pwd)
MVTOOL_PREFIX=/opt/ivot/aarch64-ca53-linux-gnueabihf-8.4/bin/aarch64-ca53-linux-gnu-
KERNELDIR ?= $(HOME)/works/dev/NT9833x/v3.02.107/BSP/linux-kernel
#KERNELDIR ?= $(HOME)/works/dev/X_na51055_v2.02.000_SCL/BSP/linux-kernel

EXTRA_CFLAGS += -O2 -g -Wno-date-time -DCHIP_NT9833x
MAKE_ENV = ARCH=arm64 CROSS_COMPILE=$(MVTOOL_PREFIX) EXTERA_CFLAGS="$(EXTRA_CFLAGS)"
INC_FLAGS += -I$(KERNELDIR)/itx

obj-m := drv_ext.o

modules:
#	$(MAKE) -C $(KERNELDIR) M=`pwd` $(MAKE_ENV) KBUILD_EXTRA_SYMBOLS=`pwd`/../spi_ipx/Module.symvers modules
	$(MAKE) -C $(KERNELDIR) M=`pwd` $(MAKE_ENV) $(INC_FLAGS)

install:
#	cp *.ko ../	

clean:
	rm -f *.o *~ *.ko core .depend  *.cmd *.mod.c *.cmd *.symvers *.order
	rm -rf .tmp_versions .*.cmd

