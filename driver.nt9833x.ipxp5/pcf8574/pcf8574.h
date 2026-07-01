#ifndef __PCF8574_H_
#define __PCF8574_H_

#define I2C_NAME(x) (x)->name

/*****************************************************************************************/
#define MODULE_NAME 		"PCF8574"
#define MODULE_VENDOR		"ITX security"
#define DOT					"."

#define MODULE_MAJOR		"1"
#define MODULE_MINOR		"0"
#define MODULE_BUILD		"002"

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

#define PCF8574_DEV_NAME					"pcf8574"

#define PCF8574_POLLING_INTERVAL(x)		((x)*HZ/100)

#define PCF8574_IOCTL_MAGIC      			'l'
#define PCF8574_IOCTL_MAXNR					0

extern void pcf8574_cntl_loopout(int ch, int is_enable);
extern int pcf8574_check_chip(void);

#endif

