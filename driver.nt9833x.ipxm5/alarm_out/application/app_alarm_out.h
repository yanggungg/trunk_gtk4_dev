#ifndef __KEYPAD_TEST_APP_H__
#define __KEYPAD_TEST_APP_H__

#define RELAY_APP_MAX_NUM			20
#define RELAY_APP_DEV_NAME         "/dev/relay"

struct relay_cmd {
	int ch;
	int period;     // per 100ms  if -1 forever
};

#define RELAY_APP_IOCTL_MAGIC		's'

#define RELAY_APP_ON                _IOW(RELAY_APP_IOCTL_MAGIC, 0,  struct relay_cmd)   // 1 ch
#define RELAY_APP_OFF               _IOW(RELAY_APP_IOCTL_MAGIC, 1,  int)    // 1 ch
#define RELAY_APP_ARI_FLAG_OFF      _IO(RELAY_APP_IOCTL_MAGIC,  2)  
#define RELAY_APP_ARI_FLAG_ON       _IO(RELAY_APP_IOCTL_MAGIC,  3)  
#define RELAY_APP_ENABLE            _IO(RELAY_APP_IOCTL_MAGIC,  4)  
#define RELAY_APP_SET_ALL           _IOW(RELAY_APP_IOCTL_MAGIC, 5,  int)    // 16ch - bitfield
#define RELAY_APP_CHG_MODE          _IOW(RELAY_APP_IOCTL_MAGIC, 6,  int)    // channel bitmask

#endif

