/**
	./merge [output filename] [input filename] .. [input filename]
	Argument 1 : Out Put Filename
	Argument 2 : logo bg
	Argument 3 : progress bar bg
	Argument 4 : progress 1
	Argument 5 : progress 2
	Argument 6 : progress 3 
	Argument 7 : warning logo
**/

#include <glib.h>
#include <stdio.h>
#include <malloc.h>
#include <string.h>

#include "merge.h"

#define MERGE_FILENAME_START		2
#define MERGE_MAX_STR				64

int main(int argc, char **argv)
{
	FILE *w_fp=NULL, *r_fp=NULL;
	unsigned int filesize=0, tot_filesize=0, curr_offs=0;
	char out_filename[MERGE_MAX_STR]={0,};
	unsigned char *buf=NULL, *buf1=NULL;
	int i=0, ret=0;

	strncpy(out_filename, argv[1], MERGE_MAX_STR);
	
	printf("Output Filename -> %s\n", argv[1]);
	/** get filesize **/
	for(i=MERGE_FILENAME_START; i<argc; i++)
	{
		if((r_fp = fopen(argv[i], "r")) == NULL)
		{
			g_warning("read file open error!!!");
			return FALSE;
		}

		fseek(r_fp, 0, SEEK_END);
		filesize = ftell(r_fp);

		g_message("Inputfile%d filename [%-32.32s] filesize [%-8d]", i - MERGE_FILENAME_START, argv[i], filesize);

		fclose(r_fp);
		tot_filesize += filesize;
	}

	g_message("Total Filesize [%d]", tot_filesize);

	buf = (guchar*)malloc(tot_filesize);        /** memory allocation **/
	if(!buf)
	{
		printf("Alloc Fail!!\n");
		return -1;
	}

	/** Write **/
	if((w_fp = fopen(out_filename, "w")) == NULL)
	{
		g_warning("write file open error!!!");
		return FALSE;
	}

	curr_offs=0;
	for(i=MERGE_FILENAME_START; i<argc; i++)
	{
		g_message("curr_offs [%d]", curr_offs);
		if((r_fp = fopen(argv[i], "r")) == NULL)
		{
			g_warning("read file open error!!!");
			return FALSE;
		}

		fseek(r_fp, 0, SEEK_END);
		filesize = ftell(r_fp);

		/** set r_fp to 0 **/
		fseek(r_fp, 0, SEEK_SET);

		if(fread(buf+curr_offs, filesize, 1, r_fp) != 1)
		{
			g_warning("%s fread error", __FUNCTION__);
			return -1;
		}

		fclose(r_fp);

		curr_offs+=filesize;
	}

	if(fwrite(buf, tot_filesize, 1, w_fp) != 1)
	{
		g_warning("%s fwrite error", __FUNCTION__);
		return -1;
	}

	g_message("created imgae... %s", out_filename);

	free(buf);
	fclose(w_fp);
	
	return 0;
}

