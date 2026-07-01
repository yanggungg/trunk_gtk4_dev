#include <stdio.h>

#include <glib.h>

#include "fw_restore.h"

int main(int argc, char **argv)
{
	int ret=0, i=0;
	gulong offs=0, filelength=0;
	FILE *fp=NULL;
	gchar smagic[4]={0,};
	gchar filename[MAX_BUF_LEN]={0,};

	NF_FW_IMAGE_LIST fwimglist;

	if((fp = fopen(argv[1], "r" )) == NULL)
	{
		g_warning("%s file open error!!! [%s]", __FUNCTION__, argv[1]);
		fclose(fp);
		return FALSE;
	}
	
	ret=get_img_header(fp, &fwimglist);
	
	if(ret == -2)
	{
		g_warning("%s fread error [%s]", __FUNCTION__, argv[1]);
		fclose(fp);
		return -1;
	}
	else if(ret == -1)
		g_warning("%s start magic check error", __FUNCTION__);	
	

	for(i=0; i<fwimglist.fwheader.sec_cnt; i++)
	{
		memset(filename, 0x0, MAX_BUF_LEN);

		if(i==FW_UBOOT)
		{
			g_message("Restore U-boot Image");
			strncpy(filename, "u-boot_1.30.img", MAX_BUF_LEN);
			filelength=fw_ntohl(fwimglist.fwheader.sec_header[i].ih_size)+IMG_HEADER_SIZE;
		}
		else if(i==FW_KERNEL)
		{
			g_message("Restore Kernel Image");
			strncpy(filename, "uImage_1.30", MAX_BUF_LEN);
			filelength=fw_ntohl(fwimglist.fwheader.sec_header[i].ih_size)+IMG_HEADER_SIZE;
		}
		else if(i==FW_DSP)
		{
			g_message("Restore DSP Image");
			strncpy(filename, "NF_DM647.img", MAX_BUF_LEN);
			filelength=fw_ntohl(fwimglist.fwheader.sec_header[i].ih_size)+IMG_HEADER_SIZE;
		}
		else if(i==FW_FS)
		{
			g_message("Restore FS Image");
			offs=ftell(fp);
			fseek(fp, IMG_HEADER_SIZE, SEEK_CUR);
			strncpy(filename, "filesystemp.img", MAX_BUF_LEN);
			filelength=fw_ntohl(fwimglist.fwheader.sec_header[i].ih_size);
		}
		else if(i==FW_LOGO)
		{
			g_message("Restore LOGO Image");
			offs=ftell(fp);
			fseek(fp, IMG_HEADER_SIZE, SEEK_CUR);
			strncpy(filename, "nf_logo.bmp", MAX_BUF_LEN);
			filelength=fw_ntohl(fwimglist.fwheader.sec_header[i].ih_size);
		}
		else if(i==FW_FPGA)
		{
			g_message("Restore FPGA Image");
			strncpy(filename, fwimglist.fwheader.sec_header[i].ih_name, MAX_BUF_LEN)+IMG_HEADER_SIZE;
			filelength=fw_ntohl(fwimglist.fwheader.sec_header[i].ih_size)+IMG_HEADER_SIZE;
		}
		else
			;

		fw_img_write(fp, filename, filelength, FW_UBOOT);

	}
	
	system("chmod 755 ./created_image");
	system("ls -la ./created_image");
	
	return 0;
}

int get_img_header(FILE *fp, NF_FW_IMAGE_LIST *fwimglist)
{
	if(fread(fwimglist, sizeof(NF_FW_IMAGE_LIST), 1, fp) !=1)
		return -2;
		
	/** start magic check **/
	if(strncmp(fwimglist->fwheader.magic, FW_MAGIC_S, 4) !=0)
		return -1;
	print_header(fwimglist);
	
}

int fw_img_write(FILE *fp, gchar *filename, gulong filelength, gint fw_type)
{
	FILE *wfp=NULL;
	gint ret=0;
	guchar buf[FILE_READ_LEN]={0,};
	guchar str_buf[256]={0,};
	
	sprintf(str_buf, "created_image/%s", filename);
	//verify file create.....   
	if((wfp = fopen(str_buf, "w")) == NULL)
	{
		g_warning("%s image_filename[%s] create error!!!",
					__FUNCTION__, filename);

		ret = FALSE;
	}

	while(1)
	{
		memset(buf, 0x0, sizeof(buf));
		if(filelength < FILE_READ_LEN)
		{
			if(fread(buf, filelength, 1, fp) !=1)
			{
				g_warning("%s Ramaining fread error.. Remaning File Length [%d]",
							__FUNCTION__, filelength);
				fclose(wfp);
				return FALSE;
			}
			if(fwrite(buf, filelength, 1, wfp) !=1)
			{
				g_warning("%s Remaming fwrite error.. Remaning File Length [%d]",
							__FUNCTION__, filelength);
				fclose(wfp);
				return FALSE;
			}
			break;
		}
		else
		{
			if(fread(buf, FILE_READ_LEN, 1, fp) != 1)
			{
				g_warning("%s fread error.. Remaning File Length [%d]",
							__FUNCTION__, filelength);
				fclose(wfp);
				return FALSE;
			}
			if(fwrite(buf, FILE_READ_LEN, 1, wfp) != 1)
			{
				g_warning("%s fwrite error.. Remaning File Length [%d]",
							__FUNCTION__, filelength);
				fclose(wfp);
				return FALSE;
			}
		}

		filelength -= FILE_READ_LEN;
		if (filelength == 0) {
			g_message("%s fwrite end [%d]", __FUNCTION__, filelength);
			break;
		}
	}

	fclose(wfp);
}

void print_header(NF_FW_IMAGE_LIST *fwimglist)
{
	gint i=0;

	g_message("filename        [%s]", fwimglist->filename);
	g_message("magic           [%s]", fwimglist->fwheader.magic);
	g_message("mode            [%s]", fwimglist->fwheader.model);
	g_message("vendor          [%s]", fwimglist->fwheader.vendor);
	g_message("sector count    [%d]", fwimglist->fwheader.sec_cnt);

	g_print("\n");
	for(i=0; i<fwimglist->fwheader.sec_cnt; i++)
	{
		g_message("================================================================");
		g_message("image name       [%s]", fwimglist->fwheader.sec_header[i].ih_name);
		g_message("image size       [%d]", fw_ntohl(fwimglist->fwheader.sec_header[i].ih_size));
		g_message("================================================================\n");
	}
}
