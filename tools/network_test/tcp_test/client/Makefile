# Comment/uncomment the following line to disable/enable debugging
DEBUG = n
PPC = n
ifeq ($(PPC), y)
CC	:= ppc_4xx-gcc
LD	:= ppc_4xx-ld
else
CC	:= arm-linux-gcc
LD	:= ld
endif

ifeq ($(DEBUG),y)
	DEBFLAGS = -O -g -DALL_DEBUG # "-O" is needed to expand inlines
else
	DEBFLAGS = -O3
endif
CFLAGS = $(DEBFLAGS)
#CFLAGS += -Wstrict-prototypes -Wno-trigraphs -Os -fno-strict-aliasing -fno-common -fno-common -pipe -iwithprefix -fomit-frame-pointer 
ifeq ($(PPC), y)
CFLAGS += -msoft-float
endif
CFLAGS += -I../../../lib

ifeq ($(PPC), y)
CFLAGS += -DBIG_ENDIAN
LIB = rt
else
LIB = rt
endif


TARGET = clent
OBJS = $(TARGET).o
SRC = clent.c 

all: .depend $(TARGET)

$(TARGET): $(SRC:.c=.o)
		$(CC) -o $@ $(SRC:.c=.o) -l$(LIB) $(CFLAGS)

clean:
	rm -f *.o *~ core .depend

depend .depend dep:
	$(CC) $(CFLAGS) -M *.c > $@


ifeq (.depend,$(wildcard .depend))
include .depend
endif
