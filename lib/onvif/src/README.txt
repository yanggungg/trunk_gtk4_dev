#	ONVIF LIBRARY MERGE DIRECTORY
#	Craete 	2014.03.04


#	DIRECTORY

build			: onvif service library create
local			: host build gSOAP (header, tool(wsdl2h, soapcpp2))

lib				: libgsoap.a, libgsoapck.a, libsoapssl.a -> .so
gsoap-2.8		: gsoap-2.8.6 source
gsoap_2.8.6.zip : gsoap 2.8.6 Original Source Zip file



