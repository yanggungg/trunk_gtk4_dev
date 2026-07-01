#include <unistd.h>
#include <string.h>
#include <fcntl.h>      //for open
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

#include "nf_param_fwver.h"

int fwver_parse_version(FW_VER_PARAM *fwver_param, char *version)
{
	char fwVersion[64]={0, };
	char *ver=NULL, *proto=NULL, *minor=NULL, *vendor=NULL;

	strncpy(fwVersion, version, sizeof(fwVersion)-1);

	ver=fwVersion;
	fwver_param->fwver_product=(int)strtoul(fwVersion, NULL, 10);

	proto=strstr(ver, ".");
	if(proto == NULL) {
		return 0;
	}
	++proto;
	fwver_param->fwver_protocol=(int)strtoul(proto, NULL, 10);

	minor=strstr(proto, ".");
	if(minor == NULL) {
		return 0;
	}
	++minor;
	fwver_param->fwver_minor=(int)strtoul(minor, NULL, 10);

	vendor=strstr(minor, ".");
	if(vendor == NULL) {
		return 0;
	}
	++vendor;
	fwver_param->fwver_vendor=(int)strtoul(vendor, NULL, 10);

	printf("fwver_product  [%d]\n", fwver_param->fwver_product);
	printf("fwver_procotol [%d]\n", fwver_param->fwver_protocol);
	printf("fwver_minor    [%d]\n", fwver_param->fwver_minor);
	printf("fwver_vendor   [%d]\n", fwver_param->fwver_vendor);

	return 1;
}

