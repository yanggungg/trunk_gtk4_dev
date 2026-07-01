#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>

#include <sys/poll.h>
#include <glib.h>
#include <linux/soundcard.h>
#include <linux/delay.h>

#include <pthread.h>

// for semaphore
#include <linux/types.h>
#include <linux/sem.h>
#include <linux/ipc.h>

#define AUDIO_DEV_NAME				"/dev/dsp"
#define AUDIO_BUFFER_SIZE			16000
//#define SNDCTL_DSP_CHANNELS			_IOWR('P', 6, int)

//struct semaphore spi_ipx_sem;

static int _semid_audio;
u_char _data_rd[AUDIO_BUFFER_SIZE], _data_wr[AUDIO_BUFFER_SIZE];

int audio_data_write(char *filename, int ch_input, int ch_read);
int audio_data_read(char *filename, int ch);
int audio_data_rw(void);
int audio_rw_test(void);
void *audio_thread_rd(void *data);
void *audio_thread_wr(void *data);

int main(int argc, char **argv)
{

	if(strcmp(argv[1], "w") == 0)
	{
		if(argc < 4)
		{
			printf("./ipx_audio w tot_ch rd_ch[filename]\n");
			return -1;
		}
		else
		{
			int ch_tot=0, ch_rd=0;
			ch_tot=strtoul(argv[2], NULL, 10);
			ch_rd=strtoul(argv[3], NULL, 10);

			audio_data_write(argv[4], ch_tot, ch_rd);
		}
	}
	else if(strcmp(argv[1], "r") == 0)
	{
		int ch=0;

		if(argc < 4)
		{
			printf("./ipx_audio r [ch] [filename]\n");
			return -1;
		}
		else
		{
			ch=strtoul(argv[2], NULL, 10);
			audio_data_read(argv[3], ch);
		}
	}
	else if(strcmp(argv[1], "rw") == 0)
	{
		audio_data_rw();
	}
	else if(strcmp(argv[1], "test") == 0)
		audio_rw_test();
	else if(strcmp(argv[1], "on") == 0)
		;
	else if(strcmp(argv[1], "off") == 0)
		;
	else
	{
		printf("Invalid Argument!!\n");
	}

	return 0;
}

int audio_data_write(char *filename, int ch_input, int ch_read)
{
	FILE *fp=NULL;
	u_char tmp[16]={0, };
	u_char buf[2]={0, };
	struct stat f_stat;
	unsigned int filesize=0, rd_size=0;
	int fd_dev=0;
	
	fd_dev=open(AUDIO_DEV_NAME, O_WRONLY);
	if(fd_dev < 0)
	{
		printf("LINE[%d] Device Open Fail!! fd_dev[%d]\n", __LINE__, fd_dev);
		return -1;
	}
	else
		printf("Device Open Success!! fd[%d]\n", fd_dev);
	
	fp=fopen(filename, "r");
	if(fp == NULL)
	{
		printf("File Open Fail!! filename[%s]\n", filename);
		close(fd_dev);
		return;
	}
	
	if(stat(filename, &f_stat) == -1)
	{
		printf("Get File Infomation Error!!\n");
		fclose(fp);
		close(fd_dev);
		return;
	}

	filesize=f_stat.st_size;
	printf("Filename[%s] Size[%d] Input_ch[%d] Read_Ch[%d]\n", filename, filesize, ch_input, ch_read);

	while(1)
	{
		if(fread(tmp, ch_input, 1, fp) != 1)
		{
			printf("File Read Error!! Filename -> %s\n", filename);
			close(fd_dev);
			fclose(fp);
			return;
		}

		write(fd_dev, &tmp[ch_read], 1);

		rd_size+=ch_input;

		if(rd_size >= filesize)
		{
			printf("Read Finish!! Filesize[%d] Read Size[%d]\n", filesize, rd_size);
			break;
		}
	}

	close(fd_dev);
	fclose(fp);
}

int audio_data_read(char *filename, int ch)
{
	FILE *fp=NULL;
	char *tmp=NULL;
	struct stat f_stat;
	unsigned int filesize=0, rd_size=0;
	int fd_dev=0, ret=0, fmt=0, speed=0;
	
	fd_dev=open(AUDIO_DEV_NAME, O_RDONLY);
	if(fd_dev < 0)
	{
		printf("LINE[%d] Device Open Fail!! fd_dev[%d]\n", __LINE__, fd_dev);
		return -1;
	}
	else
		printf("Device Open Success!! fd[%d]\n", fd_dev);

	ret = ioctl(fd_dev, SNDCTL_DSP_CHANNELS, &ch);
	if(ret < 0)
		printf("%s Ioctl error... ret[%d]\n", __FUNCTION__, ret);

	// include/lunux/soundcard.h	
	fmt=AFMT_MU_LAW;
	ret = ioctl(fd_dev, SNDCTL_DSP_SETFMT, &fmt);
	if(ret < 0)
		printf("%s Ioctl error... ret[%d]\n", __FUNCTION__, ret);
	else
		printf("%s SNDCTL_DSP_SETFMT Ioctl ret[%d]\n", __FUNCTION__, ret);

	speed=8000;
	ret = ioctl(fd_dev, SNDCTL_DSP_SPEED, &speed);
	if(ret < 0)
		printf("%s Ioctl error... ret[%d]\n", __FUNCTION__, ret);
	else
		printf("%s SNDCTL_DSP_SETFMT Ioctl ret[%d]\n", __FUNCTION__, ret);
	
	fp=fopen(filename, "w");
	if(fp == NULL)
	{
		printf("File Open Fail!! filename[%s]\n", filename);
		close(fd_dev);
		return;
	}

	printf("Filename --> %s Read Audio CH --> %dCH\n", filename, ch);
	tmp=(char *)malloc(ch);

	while(1)
	{
		if(read(fd_dev, tmp, ch) != ch)
		{
			printf("FD Read Error!!!\n");
			break;
		}

		if(fwrite(tmp, ch, 1, fp) != 1)
		{
			printf("File Write Error!!\n");
			break;
		}
	}
	
	free(tmp);
	close(fd_dev);
	fclose(fp);
}

int audio_data_rw(void)
{
	int fd_dev_read=0, fd_dev_write=0;

	fd_dev_read=open(AUDIO_DEV_NAME, O_RDONLY);
	if(fd_dev_read < 0)
	{
		printf("Device Open Fail!!\n");
		return -1;
	}
	else
		printf("Device Open Success!! fd[%d]\n", fd_dev_read);

	fd_dev_write=open(AUDIO_DEV_NAME, O_WRONLY);
	if(fd_dev_write < 0)
	{
		printf("Device Open Fail!!\n");
		return -1;
	}
	else
		printf("Device Open Success!! fd[%d]\n", fd_dev_write);

	fd_dev_write=open(AUDIO_DEV_NAME, O_WRONLY, S_IWRITE);
	if(fd_dev_write < 0)
	{
		printf("Device Open Fail!!\n");
		return -1;
	}
	else
		printf("Device Open Success!! fd[%d]\n", fd_dev_write);
	
	close(fd_dev_read);
	close(fd_dev_write);
}

void p(void)
{
   struct sembuf pbuf;

   pbuf.sem_num   = 0;
   pbuf.sem_op    = -1;
   pbuf.sem_flg   = SEM_UNDO;

   if ( -1 == semop(_semid_audio, &pbuf, 1))
	  printf( "p()-semop()\n");
}

void v(void)
{
   struct sembuf vbuf;

   vbuf.sem_num   = 0;
   vbuf.sem_op    = 1;
   vbuf.sem_flg   = SEM_UNDO;

   if ( -1 == semop(_semid_audio, &vbuf, 1))
	  printf( "v()-semop()\n");
}


int audio_rw_test(void)
{
	int id_rd=0, id_wr=0, fd_audio_rd=0, fd_audio_wr=0, ret=0, fmt=0, speed=0, ch=0;
	pthread_t p_thread_rd, p_thread_wr;
	union semun{
	   int                  val;
	   struct   semid_ds   *buf;
	   unsigned short int  *arrary;
	}  arg;


	fd_audio_rd=open(AUDIO_DEV_NAME, O_RDONLY);
	if(fd_audio_rd < 0)
	{
		printf("Device Open Fail!! fd_audio_rd[%d]\n", fd_audio_rd);
		return -1;
	}
	else
		printf("Device Open Success!! fd_audio_rd[%d]\n", fd_audio_rd);

	// capture
	ch=2;
	ret = ioctl(fd_audio_rd, SNDCTL_DSP_CHANNELS, &ch);
	if(ret < 0)
		printf("%s Ioctl error... ret[%d]\n", __FUNCTION__, ret);
	
	fmt=AFMT_MU_LAW;
	ret = ioctl(fd_audio_rd, SNDCTL_DSP_SETFMT, &fmt);
	if(ret < 0)
		printf("%s Ioctl error... ret[%d]\n", __FUNCTION__, ret);
	else
		printf("%s SNDCTL_DSP_SETFMT Ioctl ret[%d]\n", __FUNCTION__, ret);

	speed=8000;
	ret = ioctl(fd_audio_rd, SNDCTL_DSP_SPEED, &speed);
	if(ret < 0)
		printf("%s Ioctl error... ret[%d]\n", __FUNCTION__, ret);
	else
		printf("%s SNDCTL_DSP_SETFMT Ioctl ret[%d]\n", __FUNCTION__, ret);


	fd_audio_wr=open(AUDIO_DEV_NAME, O_WRONLY);
	if(fd_audio_wr < 0)
	{
		printf("Device Open Fail!! fd_audio_wr[%d]\n", fd_audio_wr);
		return -1;
	}
	else
		printf("Device Open Success!! fd_audio_wr[%d]\n", fd_audio_wr);

	// palyback
	ch=1;
	ret = ioctl(fd_audio_wr, SNDCTL_DSP_CHANNELS, &ch);
	if(ret < 0)
		printf("%s Ioctl error... ret[%d]\n", __FUNCTION__, ret);
	
	fmt=1;
	ret = ioctl(fd_audio_wr, SNDCTL_DSP_SETFMT, &fmt);
	if(ret < 0)
		printf("%s Ioctl error... ret[%d]\n", __FUNCTION__, ret);
	else
		printf("%s SNDCTL_DSP_SETFMT Ioctl ret[%d]\n", __FUNCTION__, ret);

	speed=8000;
	ret = ioctl(fd_audio_wr, SNDCTL_DSP_SPEED, &speed);
	if(ret < 0)
		printf("%s Ioctl error... ret[%d]\n", __FUNCTION__, ret);
	else
		printf("%s SNDCTL_DSP_SETFMT Ioctl ret[%d]\n", __FUNCTION__, ret);

	if ( -1 == (_semid_audio = semget( IPC_PRIVATE, 1, IPC_CREAT | 0666)))
	{
		printf( "semget()\n");
		return -1;
	}

	arg.val= 1;
	if ( -1 == semctl(_semid_audio, 0, SETVAL, arg))
	{
	   printf( "semctl()-SETVAL\n");
	   return -1;
	}

	memset(_data_rd, 0xff, sizeof(_data_rd));
	memset(_data_wr, 0xff, sizeof(_data_wr));

	// Read Thread Create
	id_rd = pthread_create(&p_thread_rd, NULL, audio_thread_rd, (void *)&fd_audio_rd);
	if (id_rd < 0)
	{
		perror("audio read thread create error : ");
		exit(0);
	}

	id_wr = pthread_create(&p_thread_wr, NULL, audio_thread_wr, (void *)&fd_audio_wr);
	if (id_wr < 0)
	{
		perror("audio read thread create error : ");
		exit(0);
	}

	pthread_join(p_thread_rd, NULL);
	pthread_join(p_thread_wr, NULL);

	if ( -1 == semctl(_semid_audio, 0, IPC_RMID, arg))
	{
	   printf( "semctl()-IPC_RMID\n");
	   return -1;
	}

}

void *audio_thread_rd(void *data)
{
	int fd=0;

	fd=*(int *)data;

	printf("FD Read Thread [%d]\n", fd);
	while(1)
	{
		if(read(fd, _data_rd, AUDIO_BUFFER_SIZE) != AUDIO_BUFFER_SIZE)
		{
			printf("FD Read Error!!!\n");
			break;
		}
//		printf("Audio Data Read\n");
		p();
		memcpy(_data_wr, _data_rd, sizeof(_data_wr));
		v();
		usleep(1000);
	}
}

void *audio_thread_wr(void *data)
{
	int fd=0, cnt=0;

	fd=*(int *)data;

	printf("FD Write Thread [%d]\n", fd);
	while(1)
	{
		p();

		for(cnt=1; cnt<AUDIO_BUFFER_SIZE; cnt+=2)
			write(fd, &_data_wr[cnt], 1);

//		printf("Audio Data Write\n");

		v();
		usleep(1000);
	}
}

