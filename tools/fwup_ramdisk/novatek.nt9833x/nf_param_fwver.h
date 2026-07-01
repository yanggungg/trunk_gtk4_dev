#ifndef __NF_PARAM_FWVER_H__
#define __NF_PARAM_FWVER_H__

typedef enum _NF_FW_VENDOR_E
{
	VENDOR_VIDECON		= 28,
	VENDOR_S1			= 30,
	VENDOR_CBC			= 32,
	VENDOR_NSOK			= 49,
	VENDOR_TAKENAKA		= 65,
	VENDOR_KOBI			= 76,
	VENDOR_KBDEVICE		= 78,
	VENDOR_S1_NOLOGO	= 130,
	VENDOR_S1_OILBANK	= 230,
	VENDOR_ITX_46GUI    = 1400,

	VENDOR_UNKNOWN      = 0xFF,
} NF_FW_VENDOR;

typedef struct _FW_VER_PARAM_T
{
    unsigned int fwver_product;
    unsigned int fwver_protocol;
    unsigned int fwver_minor;
    unsigned int fwver_vendor;
} FW_VER_PARAM;

int fwver_parse_version(FW_VER_PARAM *fwver_param, char *version);

#endif

