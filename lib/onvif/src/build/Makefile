#	Onvif 2.8.6 Library Create Makefile
#	ARCH			: arm
#	BUILD SERVICE	: event devicemgmt imaging media ptz analytics
#	DATE			: 2014.03.04

#	make 			: Source Compile and Create Shared Library
#
#	make make_wsdl	: .wsdl file -> onvif.h
#	make make_soap  : onvif.h    -> onvifC.c onvifClient.c onvifStub.h
#	make make_lib	: Create Shared Library


#	ONVIF WSDL PATH
DEVICE_MANAGE=./wsdls/onvif.org/onvif/ver10/device/wsdl/devicemgmt.wsdl
EVENT=./wsdls/onvif.org/onvif/ver10/events/wsdl/event.wsdl
DISPLAY=./wsdls/onvif.org/onvif/ver10/display.wsdl
DEVICE_IO=./wsdls/onvif.org/onvif/ver10/deviceio.wsdl
IMAGING=./wsdls/onvif.org/onvif/ver20/imaging/wsdl/imaging.wsdl
MEDIA=./wsdls/onvif.org/onvif/ver10/media/wsdl/media.wsdl
PTZ=./wsdls/onvif.org/onvif/ver20/ptz/wsdl/ptz.wsdl
RECEIVER=./wsdls/onvif.org/onvif/ver10/receiver.wsdl
RECORDING_CONTROL=./wsdls/onvif.org/onvif/ver10/recording.wsdl
RECORDING_SEARCH=./wsdls/onvif.org/onvif/ver10/search.wsdl
REMOTE_DISCOVERY_PROXY=./wsdls/onvif.org/onvif/ver10/network/wsdl/remotediscovery.wsdl
REPLAY=./wsdls/onvif.org/onvif/ver10/replay.wsdl
ANALYTICS=./wsdls/onvif.org/onvif/ver20/analytics/wsdl/analytics.wsdl
VIDEO_ANALYTICS_DEVICE=./wsdls/onvif.org/onvif/ver10/analyticsdevice.wsdl
SCHEMA=./wsdls/onvif.org/onvif/ver10/schema/onvif.xsd
ACTION_ENGINE=./wsdls/onvif.org/ver10/actionengine.wsdl
ACCESS_CONTROL=./wsdls/onvif.org/ver10/pacs/accesscontrol.wsdl
DOOR_CONTROL=./wsdls/onvif.org/ver10/pacs/doorcontrol.wsdl
ADVANCED_SECURITY=./wsdls/onvif.org/ver10/advancedsecurity/wsdl/advancedsecurity.wsdl





#	GSOAP TOOL
TOOL_PATH=../local/bin
WSDL2H=$(TOOL_PATH)/wsdl2h
SOAPCPP2=$(TOOL_PATH)/soapcpp2

#	ONVIF 
ONVIF_API_NAME=onvif
ONVIF_HEADER_NAME=onvif.h

#	ONVIF LIBRARY
PLUGIN_SRC=duration.c mecevp.c smdevp.c wsaapi.c wsseapi.c
PLUGIN_OBJS= $(PLUGIN_SRC:.c=.o)
OBJS= onvifC.o onvifClient.o $(PLUGIN_OBJS) 

#	COMPILE OPTION
#CC=arm-none-linux-gnueabi-gcc
FILESYS=/home/$(USER)/filesys_anf8g
CC=aarch64-ca53-linux-gnu-gcc
CFLAGS=-DWITH_OPENSSL -I./include -I$(FILESYS)/usr/include -O2 -fPIC

#	TARGET(Shared Library) NAME
SHARED_LIB=libonvif.so



#	Default Target
all: make_lib


#	stage 1 .wsdl -> .h
wsdl:
	$(WSDL2H) -c -d -n$(ONVIF_API_NAME) -N$(ONVIF_API_NAME) -t typemap.dat -o $(ONVIF_HEADER_NAME) $(EVENT) $(DEVICE_MANAGE) $(IMAGING) $(MEDIA) $(PTZ) $(ANALYTICS) $(DEVICE_IO)
#$(WSDL2H) -c -g -y -P -x -d -n$(ONVIF_API_NAME) -t typemap.dat -o $(ONVIF_HEADER_NAME) $(EVENT) $(DEVICE_MANAGE) $(IMAGING) $(MEDIA) $(PTZ) $(ANALYTICS) $(DISPLAY) $(DEVICE_IO) $(RECEIVER) $(RECORDING_CONTROL) $(RECORDING_SEARCH) $(REMOTE_DISCOVERY_PROXY) $(REPLAY) $(VIDEO_ANALYTICS_DEVICE) $(ACTION_ENGINE) $(ACCESS_CONTROL) $(DOOR_CONTROL) $(ADVANCED_SECURITY)
#$(WSDL2H) -P -x -c -n$(ONVIF_API_NAME) -N$(ONVIF_API_NAME) -t typemap.dat -o $(ONVIF_HEADER_NAME) $(EVENT) $(DEVICE_MANAGE) $(IMAGING) $(MEDIA) $(PTZ) $(ANALYTICS)

#	stage 2 .h -> C.c Stub.h Client.c
soap:
	$(SOAPCPP2) -c -C -n -x -I../local/share/gsoap:../local/share/gsoap/import $(ONVIF_HEADER_NAME) -p$(ONVIF_API_NAME)

#	stage 3 C.c Client.c -> libonvif.so
make_lib: $(OBJS)
	ar rf libonvif.a $^
	$(CC) -shared -o $(SHARED_LIB) -Wl,-whole-archive $^ -Wl,-no-whole-archive

%.o: %.c
	$(CC) $(CFLAGS) -c $<

install: install_nfdvr 

install_nfdv:
	cp libonvif.so ~/$(FILESYS)/NFDVR/lib/onvif/libcp onvifH.h onvifStub.h ~/filesys_anf8g/NFDVR/lib/onvif/include/gsoap-onvif-2.8/
	cp onvifH.h onvifStub.h ~/$(FILESYS)/NFDVR/lib/onvif/include/gsoap-onvif-2.8/
	cp ../local/share/gsoap/custom/duration.h ~/$(FILESYS)/NFDVR/lib/onvif/include//gsoap-onvif-2.8/
	cp ../local/include/stdsoap2.h ~/$(FILESYS)/NFDVR/lib/onvif/include/gsoap-onvif-2.8/

clean: clean_objs

clean_objs:
	rm -f $(OBJS) $(SHARED_LIB)

clean_xml:
	rm -rf xml

clean_nsmap:
	rm -rf nsmap

clean_stage2:
	rm onvif*


