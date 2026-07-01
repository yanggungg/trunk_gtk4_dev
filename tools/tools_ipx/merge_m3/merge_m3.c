/**
  How To Use
  ./merge_m3 [output file] [m3 vpss] [m3 video] [m3 dsp]
  ex)
  ./merge_m3 ipx_m3.img ./m3_files/ipx_m3vpss_debug.xem3 ./m3_files/ipx_m3video_debug.xem3 ./m3_files/ipx_dsp_debug.xe674
**/

#include <stdio.h>
#include <malloc.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>

#include <sys/poll.h>
#include <glib.h>

#define MERGE_M3_START_INPUT_FILE		2

int main(int argc, char **argv)
{
	struct stat in_stat;
	FILE *fp_in=NULL, *fp_out=NULL;
	unsigned char *buf_in=NULL;
	unsigned int fsize=0;
	int i=0;

	/** Get Infomation Input File1 **/

	fp_out=fopen(argv[1], "w");
	if(fp_out == NULL)
	{
		printf("Output File Open Error!!\n");
		return -1;	
	}

	for(i=MERGE_M3_START_INPUT_FILE; i<argc; i++)
	{

		fp_in=fopen(argv[i], "r");
		if(fp_in == NULL)
		{
			printf("Input File1 Open Error!!\n");
			fclose(fp_out);
			return -1;	
		}

		if(stat(argv[i], &in_stat) == -1)
		{
			printf("Get File Infomation Error!!\n");
			fclose(fp_out);
			fclose(fp_in);
			return -1;
		}

		printf("Input Filename[%-64.64s] -> Size[%-7d]\n", argv[i], in_stat.st_size);

		buf_in=(unsigned char *)malloc(in_stat.st_size);
		// Input File1 Read
		if(fread(buf_in, in_stat.st_size, 1, fp_in) != 1)
		{
			printf("Input File%d Read Error!!\n", (i-MERGE_M3_START_INPUT_FILE));
			goto write_fail;
		}

		// Write!!
		if(fwrite(buf_in, in_stat.st_size, 1, fp_out) != 1)
		{
			printf("Input%d File Write Error!!\n", (i-MERGE_M3_START_INPUT_FILE));
			goto write_fail;
		}


		fsize+=in_stat.st_size;
		free(buf_in);
		fclose(fp_in);
	}

	printf("Output FIle[%s] Total Size : %d\n", argv[1], fsize);

	fclose(fp_out);
	return 0;

write_fail:
	free(buf_in);
	fclose(fp_in);
	fclose(fp_out);

	return -1;
}

