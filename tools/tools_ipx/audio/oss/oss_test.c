#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/types.h>
#include <fcntl.h>
#include <string.h>
#include <linux/soundcard.h>
#ifdef _AIX
#include <sys/select.h>
#endif

#define FD_NAME		"/dev/dsp"
int main(void)
{
	int fd=0, channels=0, ret=0, open_mode=0, speed=0;

	open_mode |= O_EXCL;
	if ((fd = open (FD_NAME, open_mode, 0)) == -1)
	{
		perror (FD_NAME);
		exit (EXIT_FAILURE);
	}

	speed=8000*4;
	if (ioctl (fd, SNDCTL_DSP_SPEED, &speed) == -1)
	{
	  perror ("SNDCTL_DSP_SPEED");
	  exit (EXIT_FAILURE);
	}

	channels=4;
//	if (ioctl (fd, SNDCTL_DSP_CHANNELS, &channels) == -1)
	ret=ioctl (fd, SNDCTL_DSP_CHANNELS, &channels);
	printf("ret[%d] channels[%d]\n", ret, channels);
	if(ret == -1)
	{
		perror ("SNDCTL_DSP_CHANNELS");
		exit (EXIT_FAILURE);
	}
	channels=-1;	
	ret=ioctl (fd, SOUND_PCM_READ_CHANNELS, &channels);
	printf("ret[%d] channels[%d]\n", ret, channels);
	return 0;
}
