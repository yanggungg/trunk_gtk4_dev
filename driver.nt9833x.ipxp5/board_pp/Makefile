# Comment/uncomment the following line to disable/enable debugging

export LD_LIBRARY_PATH=/opt/aarch64-ca53-linux-gnueabihf-8.4.01/lib
PWD := $(shell pwd)
MVTOOL_PREFIX=/opt/aarch64-ca53-linux-gnueabihf-8.4.01/bin/aarch64-ca53-linux-gnu-
KERNELDIR ?= /home/$(USER)/bsp/v3.02.109.ipxp5/BSP/linux-kernel

EXTRA_CFLAGS += -O2 -g -Wno-date-time -DCONFIG_ENABLE_MICOM -DCONFIG_ENABLE_EXTHDMI
MAKE_ENV = ARCH=arm64 CROSS_COMPILE=$(MVTOOL_PREFIX) EXTERA_CFLAGS="$(EXTRA_CFLAGS)"
INC_FLAGS += -I$(KERNELDIR)/itx

#TARGET = keypad.ko remocon.ko borad_pp.ko
obj-m := board_pp.o

modules:
#	$(MAKE) -C $(KERNELDIR) M=`pwd` $(MAKE_ENV) KBUILD_EXTRA_SYMBOLS=`pwd`/../spi_ipx/Module.symvers modules
#	$(MAKE) -C $(KERNELDIR) M=`pwd` $(MAKE_ENV) $(INC_FLAGS)
	# For Micom
	$(MAKE) -C $(KERNELDIR) M=`pwd` $(MAKE_ENV) $(INC_FLAGS) KBUILD_EXTRA_SYMBOLS=`pwd`/../micom/Module.symvers KBUILD_EXTRA_SYMBOLS=`pwd`/../lt8618sxb/Module.symvers

install:
#	cp *.ko ../	

clean:
	rm -f *.o *~ *.ko core .depend  *.cmd *.mod.c *.cmd *.symvers *.order
	rm -rf .tmp_versions .*.cmd

