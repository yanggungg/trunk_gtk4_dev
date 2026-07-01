# Comment/uncomment the following line to disable/enable debugging
DEBUG = n

ifeq ($(DEBUG),y)
  DEBFLAGS = -O -g -DALL_DEBUG # "-O" is needed to expand inlines
else
  DEBFLAGS = -O2
endif

CFLAGS += $(DEBFLAGS) 
CFLAGS += -I..
CFLAGS += -DSUPPORT_DSPCON -DKERNVER_2_6 -DMODULE


ifneq ($(KERNELRELEASE),)
dspcomm-objs := nf_dspcomm.o
obj-m 	:= dspcomm.o
else
KERNELDIR ?= /home/choissi/ti-davinci_1.30
#KERNELDIR ?= /home/ugie/lsp/linux-2.6.10_mvl401_dvr_1.30
PWD := $(shell pwd)
modules:
	$(MAKE) -C $(KERNELDIR) M=$(PWD)  modules
endif

install:
	cp *.ko ../
clean:
	rm -f *.o *~ *.ko core .depend *.cmd *.mod.c

depend .depend dep:
	$(CC) $(CFLAGS) -M *.c > $@


ifeq (.depend,$(wildcard .depend))
include .depend
endif
