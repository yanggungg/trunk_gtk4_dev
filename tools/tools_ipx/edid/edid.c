#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/poll.h>
#include <sys/ioctl.h>

#include <linux/ti81xxhdmi.h>
//#include <linux/edid.h>

#define TI81XX_HDMI_DRIVER_NAME "/dev/TI81XX_HDMI"

#define HDMI_EDID_MAX_LENGTH		512

static u_char edid[HDMI_EDID_MAX_LENGTH] = {0};
typedef struct{
	u_char HEADER[8];                   // 0~7
	u_char MID[2];                      // 8~9
	u_char PID[2];                      // 10~11
	u_char S_NUMBER[4];                 // 12~15
	u_char week_manufacture[1];         // 16
	u_char year_manufacture[1];         // 17
	u_char EDID_NUM[1];                 // 18
	u_char EDID_VER[1];                 // 19
	u_char IN_FMT[1];                   // 20
	u_char IN_MAX_HSIZE[1];             // 21
	u_char IN_MAX_VSIZE[1];             // 22
	u_char DISP_GAMMA[1];               // 23
	u_char PWR_MANAGE[1];               // 24
	u_char CROMA_INFO[10];              // 25~34
	u_char EST_TIM[2];                  // 35~36
	u_char M_TIM[1];                    // 37       Manufacturer's reserved timing
	u_char STD_TIM[16];                 // 38~53
	u_char DESCRIPTOR[4][18];           // 54~71 72~89 90~107 108~125
	u_char RESERVED[1];                 // Extension Flag
	u_char CHKSUM[1];                   // Checksum. This byte should be programmed such that the sum of all 128 bytes equals 00h.
} DDC;

void ddc_established_timing(DDC *Data);


int main(void)
{
	int fd_hdmi=0, ret=0, i=0;
	unsigned int buf[64]={0, };
	DDC *ddc;

	fd_hdmi = open(TI81XX_HDMI_DRIVER_NAME, O_RDWR);
	if(fd_hdmi<0)
	{
		printf("HDMI Device Open Error!!! fd[%d]\n", fd_hdmi);
		return -1;
	}
	else
		printf("HDMI Device Open.. fd [%d]\n", fd_hdmi);

	ret=ioctl(fd_hdmi, TI81XXHDMI_READ_EDID, edid);
	if(ret<0)
		printf("JOG ONOFF Ioctl Error!!! ret[%d]\n", ret);
	
	for(i=0; i<HDMI_EDID_MAX_LENGTH; i++)
	{
		if(i!=0 && ((i%8) == 0)) printf("\n");
		printf("%02x ", edid[i]);
	}
	
	printf("\n");

	ddc=(DDC *)edid;

	ddc_established_timing(ddc);



	close(fd_hdmi);
	return 0;
}

void ddc_established_timing(DDC *Data)
{
	printf("========= Established Timing Scan Start =========\n");
	if(Data->EST_TIM[0] & 0x80)
		printf("720 x 400 @ 70Hz\n");
	if(Data->EST_TIM[0] & 0x40)
		printf("720 x 400 @ 88Hz\n");
	if(Data->EST_TIM[0] & 0x20)
		printf("640 x 480 @ 60Hz\n");
	if(Data->EST_TIM[0] & 0x10)
		printf("640 x 480 @ 67Hz\n");
	if(Data->EST_TIM[0] & 0x08)
		printf("640 x 480 @ 72Hz\n");
	if(Data->EST_TIM[0] & 0x04)
		printf("640 x 480 @ 75Hz\n");
	if(Data->EST_TIM[0] & 0x02)
		printf("800 x 600 @ 56Hz\n");
	if(Data->EST_TIM[0] & 0x01)
		printf("800 x 400 @ 60Hz\n");
	if(Data->EST_TIM[1] & 0x80)
		printf("800 x 600 @ 72Hz\n");
	if(Data->EST_TIM[1] & 0x40)
		printf("800 x 600 @ 75Hz\n");
	if(Data->EST_TIM[1] & 0x20)
		printf("832 x 624 @ 75Hz\n");
	if(Data->EST_TIM[1] & 0x10)
		printf("1024 x 768 @ 87Hz\n");
	if(Data->EST_TIM[1] & 0x08)
		printf("1024 x 768 @ 60Hz\n");
	if(Data->EST_TIM[1] & 0x04)
		printf("1024 x 768 @ 70Hz\n");
	if(Data->EST_TIM[1] & 0x02)
		printf("1024 x 768 @ 75Hz\n");
	if(Data->EST_TIM[1] & 0x01)
		printf("1280 x 1024 @ 75Hz\n");
#if 0       // pakkhman
	if(Data->EST_TIM[2] & 0x80)
		printf("1152 x 870 @ 75Hz\n");
	if((!Data->EST_TIM[0]) && (!Data->EST_TIM[1]) && (!Data->EST_TIM[2]))
		printf("No established video modes\n");
#else
	if(Data->M_TIM[0] & 0x80)       // Manufacturer's reserved timing
		printf("1152 x 870 @ 75Hz\n");
	if((!Data->EST_TIM[0]) && (!Data->EST_TIM[1]) && (!Data->M_TIM[0]))
		printf("No Established Video Modes\n");
#endif

	printf("========= Established Timing Scan Finish =========\n");
}

