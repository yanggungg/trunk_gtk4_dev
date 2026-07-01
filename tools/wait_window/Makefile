##################################################
CROSS_COMPILE = arm-hisiv200-linux-

CC      =$(CROSS_COMPILE)gcc
STRIP   =$(CROSS_COMPILE)strip
##################################################

TARGET = wait_window

LOCAL_PATH = /home/$(USER)/filesys_utm2/usr

CFLAGS = -fsigned-char -march=armv7-a -mtune=cortex-a9 -ftree-vectorize -W -Wall

INCDIR = -I$(LOCAL_PATH)/include \
		-I$(LOCAL_PATH)/local/include \
		-I$(LOCAL_PATH)/local/include/glib-2.0 \
		-I$(LOCAL_PATH)/local/lib/glib-2.0/include \
		-I$(LOCAL_PATH)/include/atk-1.0 \
		-I$(LOCAL_PATH)/include/gtk-2.0 \
		-I$(LOCAL_PATH)/lib/gtk-2.0/include \
		-I$(LOCAL_PATH)/include/cairo \
		-I$(LOCAL_PATH)/include/pango-1.0 \
		-I$(LOCAL_PATH)/include/fontconfig \
		-I$(LOCAL_PATH)/include/freetype2 \
		-I$(LOCAL_PATH)/include/libpng12 \
		-I$(LOCAL_PATH)/include/libxml2 \
		-I$(LOCAL_PATH)/include/openssl

LIBDIR = -L$(LOCAL_PATH)/local/lib \
		-L$(LOCAL_PATH)/lib

LIBS = -ldl -lz -lm -lpthread -lpthread-stubs \
		-lesmtp -lssl -lcrypto -lneon -lgnutls -lgcrypt -lgpg-error  \
		-lglib-2.0 -lgobject-2.0 -lgthread-2.0 -lgmodule-2.0 \
		-lgstreamer-0.10 -lgstbase-0.10 -lgstinterfaces-0.10 -lgstnet-0.10 \
		-lfreetype -lfontconfig -lpango-1.0 -lpangoft2-1.0 -lcairo -lpangocairo-1.0  \
		-latk-1.0 -lgtk-x11-2.0 -lgdk-x11-2.0 -lgdk_pixbuf-2.0 -lpixman-1 -lpng12 \
		-lXrandr -lXext -lXcursor -lXcomposite -lXdamage -lXfixes -lXrender -lX11 -lxcb -lXau -lXdmcp \
		-lexpat -lxml2 -lgio-2.0 -luuid -lXft -lpangoxft-1.0 -lSM -lICE
				
OBJ = wait_window.c

all :
	$(CC) -o $(TARGET) $(OBJ) $(CFLAGS) $(INCDIR) $(LIBDIR) $(LIBS)

clean:
	rm -f $(TARGET) *.o
