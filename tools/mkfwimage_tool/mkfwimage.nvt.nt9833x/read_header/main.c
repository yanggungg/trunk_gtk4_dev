#include <glib.h>
#include <stdio.h>

#define IMAGE_READ_FILE_MANE "/tftpboot/pakkhman/nf_fw_20090515_wm_v7.nbn"
#define IMAGE_WRITE_FILE_MANE "/tftpboot/pakkhman/nf_fw_h.nbn"

int main()
{
	FILE *r_fp=NULL, *w_fp=NULL;
	char buf[2048]={0,};
	gint i=0;

		if((r_fp = fopen(IMAGE_READ_FILE_MANE, "r" )) == NULL)
		{
			g_warning("%s file open error!!! [%s]", __FUNCTION__, IMAGE_READ_FILE_MANE);
			fclose(r_fp);
			return FALSE;
		}
		
		if((w_fp = fopen(IMAGE_WRITE_FILE_MANE, "w" )) == NULL)
		{
			g_warning("%s file open error!!! [%s]", __FUNCTION__, IMAGE_WRITE_FILE_MANE);
			fclose(w_fp);
			return FALSE;
		}

		for(i=0; i<64*16; i++)
	{
		fread(buf, sizeof(buf), 1, r_fp);	
		fwrite(buf, sizeof(buf), 1, w_fp);
	}
	return 0;
}

