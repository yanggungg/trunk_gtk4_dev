/**
  	For USE
	--> To Make Array ( DDC EDID Array )
		ex)
		raw data
			-> 00FFFFFFFFFFFF0038A3BE61FE0400001B0B010380FFFFFFCE0000A057499B2610484F00000001010101010101010101010101010101F41F0050410022303870030000000000001C510980A020E011101040030000000000001C000000FD003C4B1D3C0900000000000000000000000000000000000000000000000000000030

		after conversion
			->
			u_char _ddc_raw[128]={
				0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00,
				0x38, 0xA3, 0xBE, 0x61, 0xFE, 0x04, 0x00, 0x00,
				0x1B, 0x0B, 0x01, 0x03, 0x80, 0xFF, 0xFF, 0xFF,
				0xCE, 0x00, 0x00, 0xA0, 0x57, 0x49, 0x9B, 0x26,
				0x10, 0x48, 0x4F, 0x00, 0x00, 0x00, 0x01, 0x01,
				0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
				0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0xF4, 0x1F,
				0x00, 0x50, 0x41, 0x00, 0x22, 0x30, 0x38, 0x70,
				0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1C,
				0x51, 0x09, 0x80, 0xA0, 0x20, 0xE0, 0x11, 0x10,
				0x10, 0x40, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00,
				0x00, 0x1C, 0x00, 0x00, 0x00, 0xFD, 0x00, 0x3C,
				0x4B, 0x1D, 0x3C, 0x09, 0x00, 0x00, 0x00, 0x00,
				0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
				0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
				0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30
			};

	How do use thie tool?
	--> ./mk_array [output filename] [input filename]
	
**/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#include <glib.h>

int main(int argc, char **argv)
{
	gint i=0, ret=0;
	FILE *r_fp=NULL, *w_fp=NULL;
	struct stat f_stat;
	guchar buf=0;
	guint filesize=0;

	g_return_val_if_fail(argc>2, 0);
	
	if((w_fp = fopen(argv[1], "w" )) == NULL)		/** output filename **/
	{
		g_warning("%s file open error!!! [%s]", __FUNCTION__, argv[1]);
		fclose(w_fp);
		return FALSE;
	}

	if((r_fp = fopen(argv[2], "r" )) == NULL)
	{
		g_warning("%s File Open Error!!! [%s]", __FUNCTION__, argv[2]);
		fclose(r_fp);
		return FALSE;
	}
	else
		g_message("LINE[%d] File Opened -> %s", __LINE__, argv[2]);

	memset(&f_stat, 0x0, sizeof(f_stat));
	if((ret = stat(argv[2], &f_stat)) == -1)
	{
		g_warning("%s fstat error!!! filename [%s]", __FUNCTION__, argv[2]);
		return FALSE;
	}
	else
		g_message("File Size [%d]", f_stat.st_size);
	filesize=f_stat.st_size;

	fprintf(w_fp, "u_char %s[%d]={\n	", "_ddc_raw", (filesize-1)/2);
	for(i=1; i<filesize; i++)
	{
		if(fread(&buf, sizeof(guchar), 1, r_fp) != 1)
		{
			g_warning("%s fread error\n", __FUNCTION__);
			return FALSE;
		}
		
		if((i %2) != 0)
			fprintf(w_fp, "0x%c", buf);
		else
		{
			if(i == (filesize -1))
				fprintf(w_fp, "%c", buf);
			else
				fprintf(w_fp, "%c, ", buf);
		}
		
		if((i%16)==0)
			fprintf(w_fp, "\n    ");

//		g_message("buf[%c]", buf);
	}

	fprintf(w_fp, "\n};\n");

	fclose(w_fp);
	fclose(r_fp);

	return 0;
}

