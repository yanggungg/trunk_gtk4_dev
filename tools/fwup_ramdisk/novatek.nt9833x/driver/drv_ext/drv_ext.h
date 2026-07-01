#ifndef DRV_EXT_H_
#define DRV_EXT_H_

#define	DEV_NAME_DRV_EXT			"drv_ext"

typedef enum _HW_DRV_EXT_DEFINE_E
{
	DRV_FALSE	= 0,
	DRV_TRUE	= 1

} HW_DRV_EXT_DEINFE;

#define	DRV_EXT_IOCTL_MAGIC		's'

#define	DRV_EXT_IOCTL_MAXNR		3

#define DRV_EXT_SYSTEM_RESET	_IOW(DRV_EXT_IOCTL_MAGIC,	0, unsigned int)
#define DRV_EXT_CNTL_BUZZER		_IO(DRV_EXT_IOCTL_MAGIC,	1)

#endif /*DRV_EXT_H_*/

