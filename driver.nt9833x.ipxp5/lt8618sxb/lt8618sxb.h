#ifndef __LT8618SXB_H_
#define __LT8618SXB_H_

#define I2C_NAME(x) (x)->name

#if 0
/*****************************************************************************************/
#define MODULE_NAME 		"LT8618SXB"
#define MODULE_VENDOR		"ITX security"
#define DOT					"."

#define MODULE_MAJOR		"1"
#define MODULE_MINOR		"0"
#define MODULE_BUILD		"001"

struct versioninfo_t {
	const char *rcsid;
	const char *rcsvendor;
	const char *rcsversion;
	const char *rcstime;
	const char *rcvermagic;
};

static struct versioninfo_t version = {
	"$model: " MODULE_NAME " $",
	"$vendor: " MODULE_VENDOR " $",
	"$version: " MODULE_MAJOR DOT MODULE_MINOR DOT MODULE_BUILD " $",
	"$buildtime: " __DATE__" "__TIME__ " $",
	"$magic: " VERMAGIC_STRING " $"
};

/*****************************************************************************************/

#define LT8618SXB_DEV_NAME					"lt8618sxb"
#endif

#define LT8618SXB_POLLING_INTERVAL(x)		((x)*HZ/100)

#define LT8618SXB_IOCTL_MAGIC      			'l'
#define LT8618SXB_IOCTL_MAXNR					0

void lt8618sxb_resolution_change( u8 Resolution );

#endif

