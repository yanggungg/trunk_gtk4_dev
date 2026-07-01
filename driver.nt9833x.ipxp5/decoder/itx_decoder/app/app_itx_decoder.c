#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/ioctl.h>
//#include <linux/delay.h>

#include "../itx_decoder.h"

static void app_decoder_dump_chip(int fd, int idx, int chip, int bank_range);
void app_decoder_dump_chip_tp28xx(int fd_decoder, int idx, int ch);
static void app_decoder_reset(int fd_decoder, int num_ch);
static void app_decoder_dbg(int fd, char *argv1, char *argv2, char *argv3, char *argv4, char *argv5, char *argv6);
int app_decoder_dbg_audio(int fd, char *argv2);
int app_decoder_dbg_raster(int fd, char *argv2, char *argv3, char *argv4);
int app_decoder_dbg_decoder_info(int fd);
int app_decoder_dbg_decoder_ucc(int fd, char *argv2, char *argv3, char *argv4, char *argv5, char *argv6);
int app_decoder_dbg_decoder_loop(int fd, char *argv2, char *argv3, char *argv4, char *argv5, char *argv6);

#if 0
	// Tecpoint example
	/app_itx_decoder wr 0x10 1 0x15 12
	/app_itx_decoder rd 0x10 1 0x15
#endif

int main(int argc, char **argv)
{
	int fd_decoder=0;

//	fd_decoder = open("dev/"DECODER_DEV_NAME, O_RDWR);
	fd_decoder = open("/dev/decoder", O_RDWR);
	if(fd_decoder<0) {
		printf("Decoder Device Open Error!!! fd[%d]\n", fd_decoder);
		return -1;
	}
	else
		printf("Decoder Device Open.. fd [%d]\n", fd_decoder);

	if(strcmp(argv[1], "wr") == 0) {
		struct decoder_cntl_dump info;

		if(argc < 6) {
			printf("too few argument!!\n");
			return 0;
		}

		info.is_read=0;
		info.idx=(unsigned short)strtol(argv[2], NULL, 16);		// decoder idx	DECODER_IDX in itx_decoder.h
		info.chip=(unsigned short)strtol(argv[3], NULL, 16);
		info.addr=(unsigned short)strtol(argv[4], NULL, 16);

		if((info.idx == DECODER_IDX_EN332) || (info.idx == DECODER_IDX_EN334)) {
			info.data_write_word=(unsigned int)strtoul(argv[5], NULL, 16);
		}
		else {
			info.data_write=(unsigned char)strtoul(argv[5], NULL, 16);
		}

		if(ioctl(fd_decoder, DECODER_DUMP_NEW, &info) < 0 ) {
			printf("write ioctl error!!\n");
		}
		else {
			if((info.idx == DECODER_IDX_EN332) || (info.idx == DECODER_IDX_EN334)) {
				printf("Write_Wrod : decoder_idx[%d] chip[%d] addr[0x%02x] wr_data[0x%08x]\n",
						info.idx, info.chip, info.addr, info.data_write_word);
			}
			else {
				printf("Write : decoder_idx[%d] chip[%d] addr[0x%02x] wr_data[0x%02x]\n",
						info.idx, info.chip, info.addr, info.data_write);
			}
		}
	}
	else if(strcmp(argv[1], "rd") == 0) {
		struct decoder_cntl_dump info;

		if(argc < 5) {
			printf("too few argument!!\n");
			return 0;
		}

		info.is_read=1;
		info.idx=(unsigned short)strtol(argv[2], NULL, 16);		// decoder idx	DECODER_IDX in itx_decoder.h
		info.chip=(unsigned short)strtol(argv[3], NULL, 16);
		info.addr=(unsigned short)strtol(argv[4], NULL, 16);
		info.data_read=0;
		info.data_write=0;
		info.data_write_word=0;

		if(ioctl(fd_decoder, DECODER_DUMP_NEW, &info) < 0 ) {
			printf("write ioctl error!!\n");
		}
		else {
			if((info.idx == DECODER_IDX_EN332) || (info.idx == DECODER_IDX_EN334)) {
				printf("Read_Word : decoder_idx[%d] chip[%d] addr[0x%02x] rd_data[0x%08x]\n",
						info.idx, info.chip, info.addr, info.data_read_word);
			}
			else {
				printf("Read : decoder_idx[%d] chip[%d] addr[0x%02x] rd_data[0x%02x]\n",
						info.idx, info.chip, info.addr, info.data_read);
			}
		}
	}
	else if(strcmp(argv[1], "dump") == 0)
	{
		int idx=0, chip=0, bank_range=0;

		if(argc < 4)
		{
			printf("too few argument!!\n");
			return 0;
		}

		idx=(unsigned short)strtol(argv[2], NULL, 16);		// decoder idx	DECODER_IDX in itx_decoder.h
		chip=(unsigned short)strtol(argv[3], NULL, 10);

		if(idx == 10)		// NVP
		{
			if(argc < 5)
			{
				printf("too few argument!!\n");
				return 0;
			}
			bank_range=(unsigned short)strtol(argv[4], NULL, 10);
			app_decoder_dump_chip(fd_decoder, idx, chip, bank_range);
		}
		else if((idx == 0xf) || (idx == 0x10) || (idx == 0x11))		// TP28xx
			app_decoder_dump_chip_tp28xx(fd_decoder, idx, chip);

	}
	else if(strcmp(argv[1], "color") == 0)
	{
		int idx=0, chip=0;
		struct decoder_video_picture info;

		if(argc < 9)
		{
			printf("too few argument!!\n");
			return 0;
		}

		info.idx_decoder=(unsigned short)strtol(argv[2], NULL, 16);		// decoder idx	DECODER_IDX in itx_decoder.h
		info.channel=(unsigned short)strtol(argv[3], NULL, 10);
		info.brightness=(unsigned int)strtol(argv[4], NULL, 10);
		info.contrast=(unsigned int)strtol(argv[5], NULL, 10);
		info.colour=(unsigned int)strtol(argv[6], NULL, 10);
		info.hue=(unsigned int)strtol(argv[7], NULL, 10);
		info.sharpness=(unsigned int)strtol(argv[8], NULL, 10);
		if(ioctl(fd_decoder, DECODER_SET_PICTURE, &info) < 0 )
		{
			printf("write ioctl error!!\n");
		}
		else
		{
			printf("Decoder 0x%02x CH%d Color Setting!!\n", info.idx_decoder, info.channel);
			printf("bri %d cont %d colour %d hue %d sharpness %d\n", 
						info.brightness, info.contrast, info.colour, info.hue, info.sharpness);
		}
	}
	else if(strcmp(argv[1], "reset") == 0)
	{
		int num_ch=0;

		if(argc < 3)
		{
			printf("too few argument!!\n");

			return 0;
		}

		num_ch=(unsigned short)strtol(argv[2], NULL, 10);

		app_decoder_reset(fd_decoder, num_ch);
	}
	else if(strcmp(argv[1], "dbg") == 0)
	{
		struct decoder_dbg info;

		if(argc < 3)
		{
			printf("too few argument!!\n");

			return 0;
		}

		app_decoder_dbg(fd_decoder, argv[2], argv[3], argv[4], argv[5], argv[6], argv[7]);
	}

	close(fd_decoder);

	return 0;
}

static void app_decoder_dump_chip(int fd, int idx, int chip, int bank_range)
{
	u_char addr=0, bank=0;
	struct decoder_cntl_dump info;

	info.is_read=1;
	info.idx=idx;
	info.chip=chip;

	printf("--------------------[chip = %d]----------------------", chip);

	for(bank=0; bank<=bank_range; bank++)
	{
		for(addr=0; addr<=0xFF; addr++)
		{
			if(addr == 0)
			{
				printf("\n--------------------[BANK = %d]----------------------\n", bank);
				printf("     00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F\n");
				printf("----------------------------------------------------");
			}

			info.addr=(addr | (bank << 8));
			
			if(ioctl(fd, DECODER_DUMP_NEW, &info) < 0 )
			{
				printf("write ioctl error!!\n");
			}
			else
			{
				if((addr % 0x10) == 0)
					printf("\n%02x |", addr);

				printf(" %02x", info.data_read);

//				if((addr % 0xF) == 0)
//					printf("\n");
			}

			if(addr == 0xFF)
			{
				printf("\n");
				break;
			}
		}
	}
}

void app_decoder_dump_chip_tp28xx(int fd_decoder, int idx, int ch)
{
	unsigned char addr=0;
	struct decoder_cntl_dump info;

	info.is_read=1;
	info.idx=idx;
	info.chip=ch;

	for(addr=0; addr<=0xEF; addr++)
	{
		if(addr == 0)
		{
			printf("\n--------------------[CH = %d]----------------------\n", ch);
			printf("     00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F\n");
			printf("----------------------------------------------------");
		}

		info.addr=addr;
		if(ioctl(fd_decoder, DECODER_DUMP_NEW, &info) < 0 )
			printf("write ioctl error!!\n");

		if((addr % 0x10) == 0)
			printf("\n%02x |", addr);
			
		printf(" %02x", info.data_read);

		if(addr == 0xFF)
		{
			printf("\n");
			break;
		}
	}

	printf("\n");
}

// this is for nvp coloer reset
static void app_decoder_reset(int fd_decoder, int num_ch)
{
	struct decoder_cntl_dump info;
	int cnt_ch=0;

	info.idx=DECODER_IDX_NVP6124;		// decoder idx	DECODER_IDX in itx_decoder.h

#if 0
	while(1)
	{
		if(ioctl(fd_decoder, DECODER_CNTL_RESET_COLOR) < 0 )
		{
			printf("DECODER_DUMP_NEW write ioctl error!! data 0x00\n");
		}
	}
#endif

#if 0
	while(1)
	{
		for(cnt_ch=0; cnt_ch<num_ch * 4; cnt_ch++)
		{
			info.is_read=0;
			info.chip=(cnt_ch / 4);
			info.addr= (((0x5 + cnt_ch % 4) << 8) + 0x23);		// bank5 bank6 bank7 bank8
			info.data_write=0x00;

			if(ioctl(fd_decoder, DECODER_DUMP_NEW, &info) < 0 )
			{
				printf("DECODER_DUMP_NEW write ioctl error!! data 0x00\n");
			}
			else
			{
				printf("Write : decoder_idx[%d] chip[%d] addr[0x%02x] wr_data[0x%02x]\n",
						info.idx, info.chip, info.addr, info.data_write);
			}

			sleep(1);       // 1sec
			info.data_write=0x80;

			if(ioctl(fd_decoder, DECODER_DUMP_NEW, &info) < 0 )
			{
				printf("DECODER_DUMP_NEW ioctl error!! data 0x80\n");
			}
			else
			{
				printf("Write : decoder_idx[%d] chip[%d] addr[0x%02x] wr_data[0x%02x]\n",
						info.idx, info.chip, info.addr, info.data_write);
			}
			
			sleep(1);       // 1sec
		}
	}
#else
	while(1)
	{
		for(cnt_ch=0; cnt_ch<num_ch; cnt_ch++)
		{
			info.is_read=0;
			info.chip=(cnt_ch / 4);
			info.addr= (((0x5 + cnt_ch % 4) << 8) + 0x23);		// bank5 bank6 bank7 bank8
			info.data_write=0x00;

			if(ioctl(fd_decoder, DECODER_DUMP_NEW, &info) < 0 )
			{
				printf("DECODER_DUMP_NEW write ioctl error!! data 0x00\n");
			}
			else
			{
				printf("Write : decoder_idx[%d] chip[%d] addr[0x%02x] wr_data[0x%02x]\n",
						info.idx, info.chip, info.addr, info.data_write);
			}
		}

		sleep(1);       // 1sec

		for(cnt_ch=0; cnt_ch<num_ch; cnt_ch++)
		{
			info.is_read=0;
			info.chip=(cnt_ch / 4);
			info.addr= (((0x5 + cnt_ch % 4) << 8) + 0x23);		// bank5 bank6 bank7 bank8
			info.data_write=0x80;

			if(ioctl(fd_decoder, DECODER_DUMP_NEW, &info) < 0 )
			{
				printf("DECODER_DUMP_NEW ioctl error!! data 0x80\n");
			}
			else
			{
				printf("Write : decoder_idx[%d] chip[%d] addr[0x%02x] wr_data[0x%02x]\n",
						info.idx, info.chip, info.addr, info.data_write);
			}
		}
			
		sleep(1);       // 1sec
	}
#endif
}

static void app_decoder_dbg(int fd, char *argv1, char *argv2, char *argv3, char *argv4, char *argv5, char *argv6)
{
	if(strcmp(argv1, "audio") == 0)
	{
		app_decoder_dbg_audio(fd, argv2);
	}
	else if(strcmp(argv1, "raster") == 0)
	{
		app_decoder_dbg_raster(fd, argv2, argv3, argv4);
	}
	else if(strcmp(argv1, "info") == 0)
	{
		app_decoder_dbg_decoder_info(fd);
	}
	else if(strcmp(argv1, "ucc") == 0)
	{
		app_decoder_dbg_decoder_ucc(fd, argv2, argv3, argv4, argv5, argv6);
	}
	else if(strcmp(argv1, "loop") == 0)
	{
		app_decoder_dbg_decoder_loop(fd, argv2, argv3, argv4, argv5, argv6);
	}
}

int app_decoder_dbg_audio(int fd, char *argv2)
{
	struct decoder_dbg info;
	int ret=0;
	
	info.idx_dbg=DECODER_IDX_DBG_AUDIO;
	info.dbg_audio.ch=(unsigned int)strtol(argv2, NULL, 16);

	printf("decoder debug audio -> ch %d\n", info.dbg_audio.ch);
	ret=ioctl(fd, DECODER_DEBUG, &info);
	if(ret == -1)
	{
		printf("DECODER_DEBUG ioctl error!! ret %d\n", ret);
	}

	return 0;
}

int app_decoder_dbg_raster(int fd, char *argv2, char *argv3, char *argv4)
{
	struct decoder_dbg info;
	int ret=0;

	info.idx_dbg=DECODER_IDX_DBG_RASTER;
	info.dbg_raster.idx=(int)strtol(argv2, NULL, 16);
	info.dbg_raster.ch=( int)strtol(argv3, NULL, 10);
	info.dbg_raster.is_enable=( int)strtol(argv4, NULL, 10);

	printf("decoder debug raster -> idx %d chip%d ch %d\n", 
				info.dbg_raster.idx, info.dbg_raster.ch, info.dbg_raster.is_enable);
	ret=ioctl(fd, DECODER_DEBUG, &info);
	if(ret == -1)
	{
		printf("DECODER_DEBUG ioctl error!! ret %d\n", ret);
	}
}

int app_decoder_dbg_decoder_info(int fd)
{
	struct decoder_dbg info;
	int ret=0;

	info.idx_dbg=DECODER_IDX_DBG_DECODER_INFO;

	printf("decoder debug decoder info\n");
	ret=ioctl(fd, DECODER_DEBUG, &info);
	if(ret == -1)
	{
		printf("DECODER_DEBUG ioctl error!! ret %d\n", ret);
	}

	return ret;
}

int app_decoder_dbg_decoder_ucc(int fd, char *argv2, char *argv3, char *argv4, char *argv5, char *argv6)
{
	struct decoder_dbg info;
	int ret=0;

	info.idx_dbg=DECODER_IDX_DBG_UCC;
	info.dbg_raster.idx=(int)strtol(argv2, NULL, 16);
	info.dbg_ucc.camid=(char)strtol(argv3, NULL, 10);
	info.dbg_ucc.cmd=(unsigned char)strtol(argv4, NULL, 16);
	info.dbg_ucc.param=(unsigned char)strtol(argv5, NULL, 16);
	info.dbg_ucc.mode=(unsigned char)strtol(argv6, NULL, 16);

	printf("decoder debug ucc\n");
	ret=ioctl(fd, DECODER_DEBUG, &info);
	if(ret == -1)
	{
		printf("DECODER_DEBUG ioctl error!! ret %d\n", ret);
	}

	return ret;
}

/*
 *	For PCF8574
*/
int app_decoder_dbg_decoder_loop(int fd, char *argv2, char *argv3, char *argv4, char *argv5, char *argv6)
{
	struct decoder_dbg info;
	int ret=0;

	info.idx_dbg=DECODER_IDX_DBG_LOOP;
	info.dbg_loop.ch=(int)strtol(argv2, NULL, 10);
	info.dbg_loop.is_enable=(char)strtol(argv3, NULL, 10);

	printf("decoder debug loop\n");
	ret=ioctl(fd, DECODER_DEBUG, &info);
	if(ret == -1)
	{
		printf("DECODER_DEBUG ioctl error!! ret %d\n", ret);
	}

	return ret;
}

int app_decoder_dbg_decoder_init(int fd)
{
	struct decoder_resol info;
	int ret=0;

	printf("decoder debug decoder init\n");
	ret=ioctl(fd, DECODER_VIDEO_INIT, &info);
	if(ret == -1)
	{
		printf("DECODER_DEBUG ioctl error!! ret %d\n", ret);
	}

	return ret;
}

