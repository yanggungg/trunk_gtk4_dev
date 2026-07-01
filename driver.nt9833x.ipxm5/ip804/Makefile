# Comment/uncomment the following line to disable/enable debugging
export LD_LIBRARY_PATH=/opt/aarch64-ca53-linux-gnueabihf-8.4.01/lib
PWD := $(shell pwd)
MVTOOL_PREFIX=/opt/aarch64-ca53-linux-gnueabihf-8.4.01/bin/aarch64-ca53-linux-gnu-
KERNELDIR ?= /home/$(USER)/bsp/v3.02.109.ipxm5/BSP/linux-kernel
INC_FLAGS += -I$(KERNELDIR)/itx


EXTRA_CFLAGS += -O2 -g -Wno-error=date-time
MAKE_ENV = ARCH=arm64 CROSS_COMPILE=$(MVTOOL_PREFIX) EXTRA_CFLAGS="$(EXTRA_CFLAGS)"

obj-m := ip804.o 

modules:
	$(MAKE) -C $(KERNELDIR) M=`pwd` $(MAKE_ENV)
install:
#	cp *.ko ../	

clean:
	rm -f *.o *~ *.ko core .depend  *.cmd *.mod.c *.cmd *.symvers *.order
	rm -rf .tmp_versions .*.cmd
