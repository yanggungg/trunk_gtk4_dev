#ifndef __SENSOR_TEST_APP_H__
#define __SENSOR_TEST_APP_H__

#define ALARM_IN_APP_DEV_NAME			"/dev/alarm_in"

#define	ALARM_IN_IOCTL_MAGIC			's'

#define ALARM_IN_ONOFF					_IOW(ALARM_IN_IOCTL_MAGIC,   	0, int)
#define	ALARM_IN_SCAN_ALL_ON			_IO(ALARM_IN_IOCTL_MAGIC,		4)

#endif

