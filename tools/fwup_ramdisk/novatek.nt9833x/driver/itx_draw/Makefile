# Comment/uncomment the following line to disable/enable debugging
-include itx.include

export LD_LIBRARY_PATH=/opt/ivot/aarch64-ca53-linux-gnueabihf-8.4/usr/local/lib

PWD := $(shell pwd)
MVTOOL_PREFIX=/opt/ivot/aarch64-ca53-linux-gnueabihf-8.4/bin/aarch64-ca53-linux-gnu-
KERNELDIR ?= $(HOME)/works/dev/NT9833x/v3.02.107/BSP/linux-kernel
#KERNELDIR ?= $(HOME)/works/dev/X_na51055_v2.02.000_SCL/BSP/linux-kernel


#EXTRA_CFLAGS += -O2 -g -Wno-date-time
EXTRA_CFLAGS += -O2 -g -Wno-date-time -Wframe-larger-than=4096
MAKE_ENV = ARCH=arm64 CROSS_COMPILE=$(MVTOOL_PREFIX) EXTERA_CFLAGS="$(EXTRA_CFLAGS)"
INC_FLAGS += -I$(KERNELDIR)/itx

EXTRA_CFLAGS += -DCHIP_NVT -DARCH_A64

#TARGET = itx_draw.ko
obj-m := drv_itx_draw.o

drv_itx_draw-objs := itx_draw.o itx_draw_api.o itx_draw_bmp.o itx_draw_yuv.o

modules:
#	$(MAKE) -C $(KERNELDIR) M=`pwd` $(MAKE_ENV) $(INC_FLAGS) $(CFLAGS)
	$(MAKE) -C $(KERNELDIR) M=`pwd` $(MAKE_ENV) $(INC_FLAGS)

install:
#	cp *.ko ../	

clean:
	rm -f *.o *~ *.ko core .depend  *.cmd *.mod.c *.cmd *.symvers *.order
	rm -rf .tmp_versions .*.cmd

