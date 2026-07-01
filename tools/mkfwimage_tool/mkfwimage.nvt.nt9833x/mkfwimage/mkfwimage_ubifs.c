#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>		//for getopt_long
#include <string.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>

#include <getopt.h>
#include <arpa/inet.h>

#include "mkfwimage_ubifs.h"

#define IMG_HEADER_SIZE		sizeof(image_header_t)
#define IMG_LIST_SIZE		sizeof(NF_FW_IMAGE_LIST)
// 512M
//#define NAND_PAGE_SIZE		4096
//#define NAND_OOB_SIZE			200
// 256M
#define NAND_PAGE_SIZE			2048
#define NAND_OOB_SIZE			64

#define IMAGE_TABLE_MAX_NUM			16
NF_FW_NAME_LIST _namelist;

static gboolean write_image(FILE *fp, gchar *filename, NF_FW_IMAGE_LIST *fwimglist, gint is_header_write);
static gboolean get_filelength(struct stat* f_stat, gchar* filename);
static gulong crc32_header(gulong crc, guchar *buf, guint len);
static gulong crc32_data_type_a(gulong crc, FILE *fp, guint len);
static gulong crc32_data_type_b(gulong crc, FILE *fp, guint len);		/* only for filesystem */
static gulong crc_test(gulong crc, FILE *fp, guint len);

static gint __big = 0;

void swap_endian_img_hdr (int big, image_header_t *imgh)
{
	if (!big)
		return;

	imgh->ih_magic	= htobe32 (imgh->ih_magic);
	imgh->ih_hcrc	= htobe32 (imgh->ih_hcrc);
	imgh->ih_time	= htobe32 (imgh->ih_time);
	imgh->ih_size	= htobe32 (imgh->ih_size);
	imgh->ih_load	= htobe32 (imgh->ih_load);
	imgh->ih_ep		= htobe32 (imgh->ih_ep);
	imgh->ih_dcrc	= htobe32 (imgh->ih_dcrc);
}

int main(gint argc, gchar **argv)
{
	gint ret;
	
#if 1
	memset(&_namelist, 0x0, sizeof(NF_FW_NAME_LIST));

	if(!(ret = get_options(argc, argv)))
	{
		g_warning("%s Invalid option!!!", __FUNCTION__);
		return -1;
	}	
	
	if(!(ret=create_image()))
	{
		g_warning("%s Image Creat Error!!!", __FUNCTION__);
		return -1;
	}
#else
	image_read();
#endif
	
	return 0;
}

gboolean create_image(void)
{
	guint cnt=0;
	gint len=0, ret=0, sec_cnt=0;
	gchar *buf=NULL;
	gchar magicE[4]={0,};
	FILE *fp=NULL;
	struct stat	f_stat;
	gulong offset;
	int ii;

	NF_FW_IMAGE_LIST fwimglist;
	NF_FW_IMAGE_LIST_TABLE img_list_table[IMAGE_TABLE_MAX_NUM]; 

	g_return_val_if_fail(_namelist.str_outfile != NULL, 0);

	if((len = strlen(_namelist.str_outfile)) > FW_MAX_IMAGE_NAME_LEN)
	{
		g_warning("%s file name too long... len [%d]", __FUNCTION__, len);
		return FALSE;
	}

	g_message("%s Output Image path [%s]", __FUNCTION__, _namelist.str_outfile);
	
	if((fp = fopen(_namelist.str_outfile, "w" )) == NULL)
	{
		g_warning("%s file open error!!! [%s]", __FUNCTION__, _namelist.str_outfile);
		fclose(fp);
		return FALSE;
	}
	
	memset(&fwimglist, 0x0, sizeof(NF_FW_IMAGE_LIST));	
	fwrite(&fwimglist, sizeof(NF_FW_IMAGE_LIST), 1, fp);		//header write .. this is reserved...

//	g_message("%s Image Header Size [%d]", __FUNCTION__, sizeof(fwimglist));
	//loader image write	
	if(_namelist.loaderImg)
	{
		if(!(write_image(fp, _namelist.loader_name, &fwimglist, FW_LOADER_WRITE)))
		{
			fclose(fp);
			g_warning("%s Loader Image Write Error!!!", __FUNCTION__);
			return FALSE;
		}
	}
	//fdt image write	
	if(_namelist.fdtImg)
	{
		if(!(write_image(fp, _namelist.fdt_name, &fwimglist, FW_FDT_WRITE)))
		{
			fclose(fp);
			g_warning("%s FDT Image Write Error!!!", __FUNCTION__);
			return FALSE;
		}
	}
	//atf image write	
	if(_namelist.atfImg)
	{
		if(!(write_image(fp, _namelist.atf_name, &fwimglist, FW_ATF_WRITE)))
		{
			fclose(fp);
			g_warning("%s ATF Image Write Error!!!", __FUNCTION__);
			return FALSE;
		}
	}
	//uboot image write	
	if(_namelist.ubootImg)
	{
		if(!(write_image(fp, _namelist.uboot_name, &fwimglist, FW_UBOOT_WRITE)))
		{
			fclose(fp);
			g_warning("%s U-boot Image Write Error!!!", __FUNCTION__);
			return FALSE;
		}
	}
	//kernel image write
	if(_namelist.kerImg)
	{
		if(!(write_image(fp, _namelist.ker_name, &fwimglist, FW_KERNEL_WRITE)))
		{
			fclose(fp);
			g_warning("%s function\nKernel Image Write Error!!!", __FUNCTION__);
			return FALSE;
		}
	}
	//filesys image write
	if(_namelist.filesysImg)
	{
		if(!(write_image(fp, _namelist.filesys_name, &fwimglist, FW_FILESYS_WRITE)))
		{
			fclose(fp);
			g_warning("%s function\nFilesys Image Write Error!!!", __FUNCTION__);
			return FALSE;
		}
	}
	//ramdisk image write	
	if(_namelist.ramdiskImg)
	{
		if(!(write_image(fp, _namelist.ramdisk_name, &fwimglist, FW_RAMDISK_WRITE)))
		{
			fclose(fp);
			g_warning("%s function\nRamdisk Image Write Error!!!", __FUNCTION__);
			return FALSE;
		}
	}
	//logo image write	
	if(_namelist.logoImg)
	{
		if(!(write_image(fp, _namelist.logo_name, &fwimglist, FW_LOGO_WRITE)))
		{
			fclose(fp);
			g_warning("%s function\nLogo Image Write Error!!!", __FUNCTION__);
			return FALSE;
		}
	}
	//micom image write	
	if(_namelist.micomImg)
	{
		if(!(write_image(fp, _namelist.micom_name, &fwimglist, FW_MICOM_WRITE)))
		{
			fclose(fp);
			g_warning("%s function\nMicom Image Write Error!!!", __FUNCTION__);
			return FALSE;
		}
	}
	
	rewind(fp);		//file pointer to 0
	
	//image header infomation write
	if(_namelist.modelname)
		strncpy(fwimglist.fwheader.model, _namelist.str_model, 64);
	if(_namelist.vendorname) 
		strncpy(fwimglist.fwheader.vendor, _namelist.str_vendor, 32);
	if(_namelist.lang)
		strncpy(fwimglist.fwheader.lang, _namelist.str_language, 32);
	if(_namelist.option)
		strncpy(fwimglist.fwheader.option, _namelist.str_option, 64);
	if(_namelist.version)
		strncpy(fwimglist.fwheader.version, _namelist.str_version, 64);
	
	strcpy(fwimglist.filename, _namelist.str_outfile);
	strncpy(fwimglist.fwheader.magic, FW_MAGIC_S, sizeof(fwimglist.fwheader.magic));		//start magic write

#if 0
	fwimglist.fwheader.fwheader.ih_magic = IH_MAGIC;
	fwimglist.fwheader.fwheader.ih_hcrc = 0;
	fwimglist.fwheader.fwheader.ih_time = 0;
	fwimglist.fwheader.fwheader.ih_size = 0;
	fwimglist.fwheader.fwheader.ih_load = 0x0;
	fwimglist.fwheader.fwheader.ih_ep = 0;
	fwimglist.fwheader.fwheader.ih_dcrc = 0;
	fwimglist.fwheader.fwheader.ih_os = 0x1;
	fwimglist.fwheader.fwheader.ih_arch = 0x1;
	fwimglist.fwheader.fwheader.ih_type = 0x1;
	fwimglist.fwheader.fwheader.ih_comp = 0x1;
	strncpy(fwimglist.fwheader.fwheader.ih_name, "ITX NF Firmware Image", IH_NMLEN);
#endif
	
	if (__big)
	{
		swap_endian_img_hdr (__big, &fwimglist.fwheader.fwheader);

		fwimglist.fwheader.sec_cnt = htobe32 (fwimglist.fwheader.sec_cnt);

#if 1
		for (ii=0; ii<16; ii++)
		{
			image_header_t *imgh = fwimglist.fwheader.sec_header;
			swap_endian_img_hdr (__big, imgh+ii);
		}
#endif
	}

	fwrite(&fwimglist, sizeof(NF_FW_IMAGE_LIST), 1, fp);		//to update imgheader , write again
	
	
	fseek(fp, 0, SEEK_END);		//move offset to file end
	strcpy(magicE, FW_MAGIC_E);
	if(fwrite(magicE, sizeof(magicE), 1, fp) != 1)
	{
		g_warning("%s fwrite error!!!", __FUNCTION__);
		return FALSE;
	}
	
	get_tail_infomation(&fwimglist, img_list_table);
	if(fwrite(&img_list_table, sizeof(img_list_table), 1, fp) != 1)
	{
		g_warning("%s fwrite error!!!", __FUNCTION__);
		return FALSE;
	}
	fclose(fp);

	get_filelength(&f_stat, _namelist.str_outfile);
	g_message("%s function\nCreated File Name [%s] File Length [%ld]", 
				__FUNCTION__, _namelist.str_outfile, f_stat.st_size);
	
	return TRUE;
}

void swap_endian_fw_image_table (int big, NF_FW_IMAGE_LIST_TABLE *img_tbl)
{
	if (!big)
		return;

	img_tbl->ping_mtd_num	= htobe32 (img_tbl->ping_mtd_num);
	img_tbl->pong_mtd_num	= htobe32 (img_tbl->pong_mtd_num);
//	img_tbl->data_len		= htobe32 (img_tbl->data_len);
//	img_tbl->crc_check_len	= htobe32 (img_tbl->crc_check_len);
//	img_tbl->checksum		= htobe32 (img_tbl->checksum);
	img_tbl->autoplace		= htobe32 (img_tbl->autoplace);
	img_tbl->writeoob		= htobe32 (img_tbl->writeoob);
	img_tbl->img_type		= htobe32 (img_tbl->img_type);
	img_tbl->is_header_write= htobe32 (img_tbl->is_header_write);
	img_tbl->rsvd1			= htobe32 (img_tbl->rsvd1);
	img_tbl->rsvd2			= htobe32 (img_tbl->rsvd2);
}

gboolean get_tail_infomation(NF_FW_IMAGE_LIST *fwimglist, NF_FW_IMAGE_LIST_TABLE *img_list_table)
{
	gulong offs=0;
	gint i=0;
	gboolean loader_flag=0, fdt_flag=0, atf_flag=0, uboot_flag=0, ker_flag=0, ramdisk_flag=0,
			 filesys_flag=0, logo_flag=0, micom_flag=0;
	
	for(i=0; i<IMAGE_TABLE_MAX_NUM; i++)
		memset(&img_list_table[i], 0x0, sizeof(NF_FW_IMAGE_LIST_TABLE));
	
	for(i=0; i<fwimglist->fwheader.sec_cnt; i++)
	{
		if(_namelist.loaderImg & !loader_flag)
		{
			strcpy(img_list_table[i].name, "loader");
			img_list_table[i].ping_mtd_num = FW_PING_LOADER_MTD_NUM;
			img_list_table[i].pong_mtd_num = FW_PONG_LOADER_MTD_NUM;
			
			img_list_table[i].data_len = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_size);
			img_list_table[i].crc_check_len = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_size);
			img_list_table[i].autoplace = FALSE;
			img_list_table[i].writeoob = FALSE;
			img_list_table[i].img_type = FW_LOADER_WRITE;
			img_list_table[i].is_header_write = FALSE;
			img_list_table[i].checksum = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_dcrc);
			
			swap_endian_fw_image_table (__big, &img_list_table[i]);
			loader_flag = TRUE;
			continue;
		}
		if(_namelist.fdtImg & !fdt_flag)
		{
			strcpy(img_list_table[i].name, "fdt");
			img_list_table[i].ping_mtd_num = FW_PING_FDT_MTD_NUM;
			img_list_table[i].pong_mtd_num = FW_PONG_FDT_MTD_NUM;
			
			img_list_table[i].data_len = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_size);
			img_list_table[i].crc_check_len = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_size);
			img_list_table[i].autoplace = FALSE;
			img_list_table[i].writeoob = FALSE;
			img_list_table[i].img_type = FW_FDT_WRITE;
			img_list_table[i].is_header_write = FALSE;
			img_list_table[i].checksum = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_dcrc);
			
			swap_endian_fw_image_table (__big, &img_list_table[i]);
			fdt_flag = TRUE;
			continue;
		}
		
		if(_namelist.atfImg & !atf_flag)
		{
			strcpy(img_list_table[i].name, "atf");
			img_list_table[i].ping_mtd_num = FW_PING_ATF_MTD_NUM;
			img_list_table[i].pong_mtd_num = FW_PONG_ATF_MTD_NUM;
			
			img_list_table[i].data_len = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_size);
			img_list_table[i].crc_check_len = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_size);
			img_list_table[i].autoplace = FALSE;
			img_list_table[i].writeoob = FALSE;
			img_list_table[i].img_type = FW_ATF_WRITE;
			img_list_table[i].is_header_write = FALSE;
			img_list_table[i].checksum = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_dcrc);
			
			swap_endian_fw_image_table (__big, &img_list_table[i]);
			atf_flag = TRUE;
			continue;
		}
		
		if(_namelist.ubootImg & !uboot_flag)
		{
			strcpy(img_list_table[i].name, "uboot");
			img_list_table[i].ping_mtd_num = FW_PING_UBOOT_MTD_NUM;
			img_list_table[i].pong_mtd_num = FW_PONG_UBOOT_MTD_NUM;
			
			img_list_table[i].data_len = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_size);
			img_list_table[i].crc_check_len = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_size);
			img_list_table[i].autoplace = FALSE;
			img_list_table[i].writeoob = FALSE;
			img_list_table[i].img_type = FW_UBOOT_WRITE;
			img_list_table[i].is_header_write = FALSE;
			img_list_table[i].checksum = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_dcrc);
			
			swap_endian_fw_image_table (__big, &img_list_table[i]);
			uboot_flag = TRUE;
			continue;
		}
		
		if(_namelist.kerImg & !ker_flag)
		{
			strcpy(img_list_table[i].name, "kernel");
			img_list_table[i].ping_mtd_num = FW_PING_KERNEL_MTD_NUM;
			img_list_table[i].pong_mtd_num = FW_PONG_KERNEL_MTD_NUM;
			
			if (__big)
				img_list_table[i].data_len = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_size) + IMG_HEADER_SIZE;
			else
				img_list_table[i].data_len = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_size) + IMG_HEADER_SIZE;
			img_list_table[i].crc_check_len = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_size);
			img_list_table[i].autoplace = FALSE;
			img_list_table[i].writeoob = FALSE;
			img_list_table[i].img_type = FW_KERNEL_WRITE;
			img_list_table[i].is_header_write = TRUE;
			img_list_table[i].checksum = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_dcrc);
			
			swap_endian_fw_image_table (__big, &img_list_table[i]);
			ker_flag = TRUE;
			continue;
		}
	
		if(_namelist.filesysImg & !filesys_flag)
		{
			strcpy(img_list_table[i].name, "filesys");
			img_list_table[i].ping_mtd_num = FW_PING_FILESYS_MTD_NUM;
			img_list_table[i].pong_mtd_num = FW_PONG_FILESYS_MTD_NUM;
			
			img_list_table[i].data_len = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_size);
			img_list_table[i].crc_check_len = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_size);
			img_list_table[i].autoplace = FALSE;
			img_list_table[i].writeoob = FALSE;
			img_list_table[i].img_type = FW_FILESYS_WRITE;
			#if 1
				img_list_table[i].is_header_write = FALSE;
			#else
				img_list_table[i].is_header_write = TRUE;
			#endif
			img_list_table[i].checksum = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_dcrc);
			
			swap_endian_fw_image_table (__big, &img_list_table[i]);
			filesys_flag = TRUE;
			continue;
		}
		
		if(_namelist.ramdiskImg & !ramdisk_flag)
		{
			strcpy(img_list_table[i].name, "ramdisk");
			img_list_table[i].ping_mtd_num = FW_PING_RAMDISK_MTD_NUM;
			img_list_table[i].pong_mtd_num = FW_PONG_RAMDISK_MTD_NUM;
			
			#if defined(CHIP_NT9833X)
				img_list_table[i].data_len = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_size) + IMG_HEADER_SIZE;
			#else
				img_list_table[i].data_len = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_size);
			#endif
			img_list_table[i].crc_check_len = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_size);
			img_list_table[i].autoplace = FALSE;
			img_list_table[i].writeoob = FALSE;
			img_list_table[i].img_type = FW_RAMDISK_WRITE;
			img_list_table[i].is_header_write = TRUE;
			img_list_table[i].checksum = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_dcrc);
			
			swap_endian_fw_image_table (__big, &img_list_table[i]);
			ramdisk_flag = TRUE;
			continue;
		}

		if(_namelist.logoImg & !logo_flag)
		{
			strcpy(img_list_table[i].name, "logo");
			img_list_table[i].ping_mtd_num = FW_PING_LOGO_MTD_NUM;
			img_list_table[i].pong_mtd_num = FW_PONG_LOGO_MTD_NUM;
			
			img_list_table[i].data_len = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_size);
			img_list_table[i].crc_check_len = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_size);
			img_list_table[i].autoplace = FALSE;
			img_list_table[i].writeoob = FALSE;
			img_list_table[i].img_type = FW_LOGO_WRITE;
			img_list_table[i].is_header_write = FALSE;
			img_list_table[i].checksum = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_dcrc);
			
			swap_endian_fw_image_table (__big, &img_list_table[i]);
			logo_flag = TRUE;
			continue;
		}
		
		if(_namelist.micomImg & !micom_flag)
		{
			strcpy(img_list_table[i].name, "micom");
			img_list_table[i].ping_mtd_num = FW_PING_MICOM_MTD_NUM;
			img_list_table[i].pong_mtd_num = FW_PONG_MICOM_MTD_NUM;
			
			img_list_table[i].data_len = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_size) + IMG_HEADER_SIZE;
			img_list_table[i].crc_check_len = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_size);
			img_list_table[i].autoplace = FALSE;
			img_list_table[i].writeoob = FALSE;
			img_list_table[i].img_type = FW_MICOM_WRITE;
			img_list_table[i].is_header_write = TRUE;
			img_list_table[i].checksum = fw_ntohl(fwimglist->fwheader.sec_header[i].ih_dcrc);
			
			swap_endian_fw_image_table (__big, &img_list_table[i]);
			micom_flag = TRUE;
			continue;
		}
	}
#if 0
	for(i=0; i<fwimglist->fwheader.sec_cnt; i++)
	{
		g_print("img_name     [%s]\n", img_list_table[i].name);
		g_print("img_type     [%d]\n", img_list_table[i].img_type);
		g_print("ping mtd num [%d]\n", img_list_table[i].ping_mtd_num);
		g_print("pong mtd num [%d]\n", img_list_table[i].pong_mtd_num);
	}
#endif
	return TRUE;
}


static gboolean write_image(FILE *fp, gchar *filename, NF_FW_IMAGE_LIST *fwimglist, gint is_header_write)
{
	FILE *ifp = NULL;
	guint filelength=0;
	struct stat	f_stat;
	gchar buf[FILE_READ_LEN] = {0,};
	gchar imgheader_buf[IMG_HEADER_SIZE]={0,};
	glong offset=0;

	if(get_filelength(&f_stat, filename)!= TRUE)
		return FALSE;
		
	filelength = f_stat.st_size;

	g_message("%s function\nImage Filename to write [%s] Image File Length [%d]", __FUNCTION__, filename, filelength);

	if((ifp = fopen(filename, "r")) == NULL)
	{
		g_warning("%s Image File Open Error!!! Image Name [%s]", __FUNCTION__, filename);
		fclose(ifp);
		return FALSE;
	}

	#if 0
	if((is_header_write == FW_FILESYS_WRITE) || (is_header_write == FW_LOGO_WRITE)) {
	#endif
	if(is_header_write == FW_FILESYS_WRITE) {

		guint checksum=0;
		//first, you must header write .. this do not include image_header_t
		//but you must write filesys infomation to header
		image_header_t imgh;
		/*
			To do
			write filesys header infomation
		*/
		memset(&imgh , 0x0, IMG_HEADER_SIZE);		//reserved..

		#if 0 // YAFFS2
			if(is_header_write == FW_LOGO_WRITE)
				checksum = crc32_data_type_a(0, ifp, filelength);
			else
				checksum = crc32_data_type_b(0, ifp, filelength);
		#else //UBIFS
			checksum = crc32_data_type_a(0, ifp, filelength);
		#endif
		rewind(ifp);	//for data write to bottom while()
		
		//data crc write
		imgh.ih_dcrc = fw_htonl(checksum);
		fwimglist->fwheader.sec_header[fwimglist->fwheader.sec_cnt].ih_dcrc = imgh.ih_dcrc;
		//magic
		imgh.ih_magic = IH_MAGIC;
		fwimglist->fwheader.sec_header[fwimglist->fwheader.sec_cnt].ih_magic = IH_MAGIC;
		//size
		imgh.ih_size = fw_htonl(filelength);
		fwimglist->fwheader.sec_header[fwimglist->fwheader.sec_cnt].ih_size = fw_htonl(filelength);
		//time
		fwimglist->fwheader.sec_header[fwimglist->fwheader.sec_cnt].ih_time = fw_htonl(f_stat.st_mtime);
		//filename
		if(is_header_write == FW_FILESYS_WRITE)
		{
			strncpy(imgh.ih_name , "Filesystem", IH_NMLEN);
			strncpy(fwimglist->fwheader.sec_header[fwimglist->fwheader.sec_cnt].ih_name, imgh.ih_name, IH_NMLEN);
		}
		#if 0
			else if(is_header_write == FW_LOGO_WRITE)
			{
				strncpy(imgh.ih_name , "Logo Image", IH_NMLEN);
				strncpy(fwimglist->fwheader.sec_header[fwimglist->fwheader.sec_cnt].ih_name, imgh.ih_name, IH_NMLEN);
			}
		#endif
		else
		{
			strncpy(imgh.ih_name , filename, IH_NMLEN);
			strncpy(fwimglist->fwheader.sec_header[fwimglist->fwheader.sec_cnt].ih_name , filename, 32);
		}

		//hcrc
		imgh.ih_hcrc = 0;
		checksum = crc32_header(0, (gchar *)&imgh, IMG_HEADER_SIZE);		//calculate header crc and save
		imgh.ih_hcrc = fw_htonl(checksum);
		fwimglist->fwheader.sec_header[fwimglist->fwheader.sec_cnt].ih_hcrc = imgh.ih_hcrc;

		swap_endian_img_hdr (__big, &imgh);

		fwrite(&imgh, IMG_HEADER_SIZE, 1, fp);		//write header
	}
	else
	{
		//first header copy
		fread(imgheader_buf, IMG_HEADER_SIZE, 1, ifp);
		memcpy(&fwimglist->fwheader.sec_header[fwimglist->fwheader.sec_cnt], imgheader_buf, IMG_HEADER_SIZE);
		rewind(ifp);	//file pointer to 0
	}

	fwimglist->fwheader.sec_cnt++;
	
	while(1)
	{
		memset(buf, 0x0, sizeof(buf));
		if(filelength < FILE_READ_LEN)
		{
			if(fread(buf, filelength, 1, ifp) !=1)
			{
				g_warning("%s Ramaining fread error.. Remaning File Length [%d]",
							__FUNCTION__, filelength);
				return FALSE;
			}
			if(fwrite(buf, filelength, 1, fp) !=1)
			{
				g_warning("%s Remaming fwrite error.. Remaning File Length [%d]",
					   		__FUNCTION__, filelength);
				return FALSE;
			}
			break;
		}
		else
		{
			if(fread(buf, FILE_READ_LEN, 1, ifp) != 1)
			{
				g_warning("%s fread error.. Remaning File Length [%d]",
							__FUNCTION__, filelength);
				return FALSE;
			}
			if(fwrite(buf, FILE_READ_LEN, 1, fp) != 1)
			{
				g_warning("%s fwrite error.. Remaning File Length [%d]",
							__FUNCTION__, filelength);
				return FALSE;
			}
		}
		
		filelength -= FILE_READ_LEN;
		if (filelength == 0) {
			g_message("%s fwrite end [%d]", __FUNCTION__, filelength);
			break;
		}
	}

	fclose(ifp);

	return TRUE;
}

static gboolean get_filelength(struct stat* f_stat, gchar* filename)
{
	gint ret;

	memset(f_stat , 0x0, sizeof(f_stat));
	if((ret = stat(filename, f_stat)) == -1)
	{
		g_warning("%s fstat error!!! filename [%s]", __FUNCTION__, filename);
		return FALSE;
	}
	return TRUE;
}

gboolean get_options(gint argc, gchar **argv)
{
	gint option_index=0;
	gint c=0, len=0;
	gchar *short_options = "a:u:d:k:f:l:b:p:e:m:r:";

	static const struct option long_options[] = {
		{"model", 1, 0, 0},
		{"vendor", 1, 0, 0},
		{"lang", 1, 0, 0},
		{"option", 1, 0, 0},
		{"version", 1, 0, 0},
		{"outfilename", 1, 0, 0},
		{"help", no_argument, 0, 0},
		{0, 0, 0, 0},
	};

	printf("%s line%d\n", __FUNCTION__, __LINE__);
	for(;;)
	{
		if (c == EOF) {
			break;
		}

//		c = getopt(argc, argv, short_options);
		c = getopt_long(argc, argv, short_options,
							long_options, &option_index);	
		switch(c)
		{
			case 0:
				switch(option_index)
				{
					case 0:
						_namelist.modelname=1;
						if(optarg)
							strncpy(_namelist.str_model, optarg, FW_MAX_IMAGE_NAME_LEN);
						else
							g_warning("%s optart is NULL", __FUNCTION__);
						break;
					case 1:
						_namelist.vendorname = 1;
						if(optarg)
							strncpy(_namelist.str_vendor, optarg, FW_MAX_IMAGE_NAME_LEN);
						else
							g_warning("%s optart is NULL", __FUNCTION__);
						break;
					case 2:
						_namelist.lang = 1;
						if(optarg)
							strncpy(_namelist.str_language, optarg, FW_MAX_IMAGE_NAME_LEN);
						else
							g_warning("%s optart is NULL", __FUNCTION__);
						break;
					case 3:
						_namelist.option = 1;
						if(optarg)
							strncpy(_namelist.str_option, optarg, FW_MAX_IMAGE_NAME_LEN);
						else
							g_warning("%s optart is NULL", __FUNCTION__);
						break;
					case 4:
						_namelist.version = 1;
						if(optarg)
							strncpy(_namelist.str_version, optarg, FW_MAX_IMAGE_NAME_LEN);
						else
							g_warning("%s optart is NULL", __FUNCTION__);
						break;
					case 5:
						_namelist.outfilename = 1;
						if(optarg)
							strncpy(_namelist.str_outfile, optarg, FW_MAX_IMAGE_NAME_LEN);
						else
							g_warning("%s optart is NULL", __FUNCTION__);
						break;
					case 6:
						g_message("%s\n<Using Example>\n"
									"./mkfwimage -d ./IMAGE/NF_DM647.img -u ./IMAGE/u-boot.img -k "
									"./IMAGE/uImage -f ./IMAGE/filesys_tinyx.img "
									"--outfilename=/home/pakkhman/filesys/FWIMAGE/nf_firmware_1.1.1 "
									"--model=NF_122 --vendor=ITX SECURITY --lang=English "
									"--option=IP Camera --version=nf_firmware_1.1.1\n\n"
									"<Option Explanation>\n"
									"  -a <atf image>\n"
									"  -b <bmp logo image>\n"
									"  -u <uboot image>\n"
									"  -d <Novatek fdt image>\n"
									"  -k <kernel image>\n"
									"  -f <filesys image>\n"
									"  -l <loader>\n"
									"  -e (big-endian)\n"
									"  --outfilename=<filepath/filename>\n"
									"  --model=<mode name>\n"
									"  --vendor=<vendor name>\n"
									"  --lang=<language>\n"
									"  --option=<option>\n"
									"  --version=<version>", __FUNCTION__);
						exit(0);
					default :
						g_warning("%s Worng option!!!", __FUNCTION__);
						return FALSE;
				}
				break;
			case 'a':
				_namelist.atfImg =1;
				printf("a [%s]\n", optarg);
				strncpy(_namelist.atf_name, optarg, FW_MAX_IMAGE_NAME_LEN);
				break;
			case 'u':
				_namelist.ubootImg =1;
				printf("u [%s]\n", optarg);
				strncpy(_namelist.uboot_name, optarg, FW_MAX_IMAGE_NAME_LEN);
				break;
			case 'd':
				_namelist.fdtImg = 1;
				printf("d [%s]\n", optarg);
				strncpy(_namelist.fdt_name, optarg, FW_MAX_IMAGE_NAME_LEN);
				break;
			case 'b':
				_namelist.logoImg = 1;
				printf("b [%s]\n", optarg);
				strncpy(_namelist.logo_name, optarg, FW_MAX_IMAGE_NAME_LEN);
				break;
			case 'k':
				_namelist.kerImg = 1;
				printf("k [%s]\n", optarg);
				strncpy(_namelist.ker_name, optarg, FW_MAX_IMAGE_NAME_LEN);
				break;
			case 'r':		// ramdisk image
				_namelist.ramdiskImg = 1;
				printf("k [%s]\n", optarg);
				strncpy(_namelist.ramdisk_name, optarg, FW_MAX_IMAGE_NAME_LEN);
				break;
			case 'f':
				_namelist.filesysImg = 1;
				printf("f [%s]\n", optarg);
				strncpy(_namelist.filesys_name, optarg, FW_MAX_IMAGE_NAME_LEN);
				break;
			case 'l':
				_namelist.loaderImg = 1;
				printf("l [%s]\n", optarg);
				strncpy(_namelist.loader_name, optarg, FW_MAX_IMAGE_NAME_LEN);
				break;
			case 'm':		// micom image
				_namelist.micomImg = 1;
				printf("p [%s]\n", optarg);
				strncpy(_namelist.micom_name, optarg, FW_MAX_IMAGE_NAME_LEN);
				break;
			case 'e':
				printf ("big-endian\n");
				__big = 1;
				break;
			case '?':
				g_warning("%s Unknown option '%c'", __FUNCTION__, c);
				return FALSE;
		}
	}
	
	g_message("%s function\noptions ==> loader [%d] fdtImg [%d] atfImg [%d] ubootImg [%d] kerImg [%d] filesysImg [%d]"
				" ramdiskImge [%d] logoImg [%d] micom [%d]",
					__FUNCTION__, _namelist.loaderImg, _namelist.fdtImg, _namelist.atfImg, _namelist.ubootImg, 
					_namelist.kerImg, _namelist.filesysImg, _namelist.ramdiskImg, _namelist.logoImg, _namelist.micomImg);

	g_print("================================================================================\n");
	if(_namelist.loaderImg)
		g_message("loader   image name     [%s]", _namelist.loader_name);
	if(_namelist.fdtImg)
		g_message("fdt      image name     [%s]", _namelist.fdt_name);
	if(_namelist.atfImg)
		g_message("atf      image name     [%s]", _namelist.atf_name);
	if(_namelist.ubootImg)
		g_message("uboot    image name     [%s]", _namelist.uboot_name);
	if(_namelist.kerImg)
		g_message("kernel   image name     [%s]", _namelist.ker_name);
	if(_namelist.ramdiskImg)
		g_message("ramdisk  image name     [%s]", _namelist.ramdisk_name);
	if(_namelist.filesysImg)
		g_message("filesys  image name     [%s]", _namelist.filesys_name);
	if(_namelist.logoImg)
		g_message("logo     image name     [%s]", _namelist.logo_name);
	if(_namelist.micomImg)
		g_message("micom     image name     [%s]", _namelist.micom_name);
	if(_namelist.outfilename)
		g_message("outfilename image name  [%s]", _namelist.str_outfile);
	if(_namelist.modelname)
		g_message("modelname image name    [%s]", _namelist.str_model);
	
	//long option
	if(_namelist.modelname)
		g_message("model name              [%s]", _namelist.str_model);
	if(_namelist.vendorname) 
		g_message("vendor name             [%s]", _namelist.str_vendor);
	if(_namelist.lang)
		g_message("language                [%s]", _namelist.str_language);
	if(_namelist.option)
		g_message("option                  [%s]", _namelist.str_option);
	if(_namelist.version)
		g_message("version                 [%s]", _namelist.str_version);
	g_print("================================================================================\n");
	
	return TRUE;
}

#define DO1(buf) crc = crc_table[((int)crc ^ (*buf++)) & 0xff] ^ (crc >> 8);
#define DO2(buf)  DO1(buf); DO1(buf);
#define DO4(buf)  DO2(buf); DO2(buf);
#define DO8(buf)  DO4(buf); DO4(buf);

static const gulong crc_table[256] = {
	0x00000000L, 0x77073096L, 0xee0e612cL, 0x990951baL, 0x076dc419L,
	0x706af48fL, 0xe963a535L, 0x9e6495a3L, 0x0edb8832L, 0x79dcb8a4L,
	0xe0d5e91eL, 0x97d2d988L, 0x09b64c2bL, 0x7eb17cbdL, 0xe7b82d07L,
	0x90bf1d91L, 0x1db71064L, 0x6ab020f2L, 0xf3b97148L, 0x84be41deL,
	0x1adad47dL, 0x6ddde4ebL, 0xf4d4b551L, 0x83d385c7L, 0x136c9856L,
	0x646ba8c0L, 0xfd62f97aL, 0x8a65c9ecL, 0x14015c4fL, 0x63066cd9L,
	0xfa0f3d63L, 0x8d080df5L, 0x3b6e20c8L, 0x4c69105eL, 0xd56041e4L,
	0xa2677172L, 0x3c03e4d1L, 0x4b04d447L, 0xd20d85fdL, 0xa50ab56bL,
	0x35b5a8faL, 0x42b2986cL, 0xdbbbc9d6L, 0xacbcf940L, 0x32d86ce3L,
	0x45df5c75L, 0xdcd60dcfL, 0xabd13d59L, 0x26d930acL, 0x51de003aL,
	0xc8d75180L, 0xbfd06116L, 0x21b4f4b5L, 0x56b3c423L, 0xcfba9599L,
	0xb8bda50fL, 0x2802b89eL, 0x5f058808L, 0xc60cd9b2L, 0xb10be924L,
	0x2f6f7c87L, 0x58684c11L, 0xc1611dabL, 0xb6662d3dL, 0x76dc4190L,
	0x01db7106L, 0x98d220bcL, 0xefd5102aL, 0x71b18589L, 0x06b6b51fL,
	0x9fbfe4a5L, 0xe8b8d433L, 0x7807c9a2L, 0x0f00f934L, 0x9609a88eL,
	0xe10e9818L, 0x7f6a0dbbL, 0x086d3d2dL, 0x91646c97L, 0xe6635c01L,
	0x6b6b51f4L, 0x1c6c6162L, 0x856530d8L, 0xf262004eL, 0x6c0695edL,
	0x1b01a57bL, 0x8208f4c1L, 0xf50fc457L, 0x65b0d9c6L, 0x12b7e950L,
	0x8bbeb8eaL, 0xfcb9887cL, 0x62dd1ddfL, 0x15da2d49L, 0x8cd37cf3L,
	0xfbd44c65L, 0x4db26158L, 0x3ab551ceL, 0xa3bc0074L, 0xd4bb30e2L,
	0x4adfa541L, 0x3dd895d7L, 0xa4d1c46dL, 0xd3d6f4fbL, 0x4369e96aL,
	0x346ed9fcL, 0xad678846L, 0xda60b8d0L, 0x44042d73L, 0x33031de5L,
	0xaa0a4c5fL, 0xdd0d7cc9L, 0x5005713cL, 0x270241aaL, 0xbe0b1010L,
	0xc90c2086L, 0x5768b525L, 0x206f85b3L, 0xb966d409L, 0xce61e49fL,
	0x5edef90eL, 0x29d9c998L, 0xb0d09822L, 0xc7d7a8b4L, 0x59b33d17L,
	0x2eb40d81L, 0xb7bd5c3bL, 0xc0ba6cadL, 0xedb88320L, 0x9abfb3b6L,
	0x03b6e20cL, 0x74b1d29aL, 0xead54739L, 0x9dd277afL, 0x04db2615L,
	0x73dc1683L, 0xe3630b12L, 0x94643b84L, 0x0d6d6a3eL, 0x7a6a5aa8L,
	0xe40ecf0bL, 0x9309ff9dL, 0x0a00ae27L, 0x7d079eb1L, 0xf00f9344L,
	0x8708a3d2L, 0x1e01f268L, 0x6906c2feL, 0xf762575dL, 0x806567cbL,
	0x196c3671L, 0x6e6b06e7L, 0xfed41b76L, 0x89d32be0L, 0x10da7a5aL,
	0x67dd4accL, 0xf9b9df6fL, 0x8ebeeff9L, 0x17b7be43L, 0x60b08ed5L,
	0xd6d6a3e8L, 0xa1d1937eL, 0x38d8c2c4L, 0x4fdff252L, 0xd1bb67f1L,
	0xa6bc5767L, 0x3fb506ddL, 0x48b2364bL, 0xd80d2bdaL, 0xaf0a1b4cL,
	0x36034af6L, 0x41047a60L, 0xdf60efc3L, 0xa867df55L, 0x316e8eefL,
	0x4669be79L, 0xcb61b38cL, 0xbc66831aL, 0x256fd2a0L, 0x5268e236L,
	0xcc0c7795L, 0xbb0b4703L, 0x220216b9L, 0x5505262fL, 0xc5ba3bbeL,
	0xb2bd0b28L, 0x2bb45a92L, 0x5cb36a04L, 0xc2d7ffa7L, 0xb5d0cf31L,
	0x2cd99e8bL, 0x5bdeae1dL, 0x9b64c2b0L, 0xec63f226L, 0x756aa39cL,
	0x026d930aL, 0x9c0906a9L, 0xeb0e363fL, 0x72076785L, 0x05005713L,    //200
	0x95bf4a82L, 0xe2b87a14L, 0x7bb12baeL, 0x0cb61b38L, 0x92d28e9bL,
	0xe5d5be0dL, 0x7cdcefb7L, 0x0bdbdf21L, 0x86d3d2d4L, 0xf1d4e242L,    //210
	0x68ddb3f8L, 0x1fda836eL, 0x81be16cdL, 0xf6b9265bL, 0x6fb077e1L,
	0x18b74777L, 0x88085ae6L, 0xff0f6a70L, 0x66063bcaL, 0x11010b5cL,
	0x8f659effL, 0xf862ae69L, 0x616bffd3L, 0x166ccf45L, 0xa00ae278L,
	0xd70dd2eeL, 0x4e048354L, 0x3903b3c2L, 0xa7672661L, 0xd06016f7L,
	0x4969474dL, 0x3e6e77dbL, 0xaed16a4aL, 0xd9d65adcL, 0x40df0b66L,
	0x37d83bf0L, 0xa9bcae53L, 0xdebb9ec5L, 0x47b2cf7fL, 0x30b5ffe9L,
	0xbdbdf21cL, 0xcabac28aL, 0x53b39330L, 0x24b4a3a6L, 0xbad03605L,
	0xcdd70693L, 0x54de5729L, 0x23d967bfL, 0xb3667a2eL, 0xc4614ab8L,    //250
	0x5d681b02L, 0x2a6f2b94L, 0xb40bbe37L, 0xc30c8ea1L, 0x5a05df1bL,
	0x2d02ef8dL
};

static gulong crc32_header(gulong crc, guchar *buf, guint len)
{
	crc = crc ^ 0xffffffffL;
	while (len >= 8)
	{
		DO8(buf);
		len -= 8;
	}

	if (len) do {
		DO1(buf);
	} while (--len);

	return crc ^ 0xffffffffL;
}

static gulong crc32_data_type_a(gulong crc, FILE *fp, guint len)
{
	guchar buf[8] = {0,};
	guchar *ptr;
	guint size = 0;

	crc = crc ^ 0xffffffffL;
	while (len >= 8)
	{
		memset(buf, 0x0, sizeof(buf));
		ptr = buf;
#if 0
		if(size!=0 && (size%NAND_PAGE_SIZE) == 0)
		{
			fseek(fp, NAND_OOB_SIZE, SEEK_CUR);
			len -= NAND_OOB_SIZE;
			size = 0;
		}
#endif
		if(len <= 0)
			break;
		
		if(fread(buf, 8, 1, fp) != 1)
		{
			g_warning("%s data fread() Error!!!", __FUNCTION__);
			return -1;
		}
		
		DO8(ptr);
		len -= 8;
		size += 8;
	}

	if (len) do {
		memset(buf, 0x0, sizeof(buf));
		ptr = buf;
		
		if(fread(buf, 1, 1, fp) != 1)
		{
			g_warning("%s Remaining data fread() Error!!!", __FUNCTION__);
			return -1;
		}

		DO1(ptr);
	} while (--len);
	
	return crc ^ 0xffffffffL;
}

//only for filesystem..  without oob area
static gulong crc32_data_type_b(gulong crc, FILE *fp, guint len)
{
	guchar buf[8] = {0,};
	guchar *ptr;
	guint size = 0;

	crc = crc ^ 0xffffffffL;
	while (len >= 8)
	{
		memset(buf, 0x0, sizeof(buf));
		ptr = buf;

		if(size!=0 && (size%NAND_PAGE_SIZE) == 0)
		{
			fseek(fp, NAND_OOB_SIZE, SEEK_CUR);
			len -= NAND_OOB_SIZE;
			size = 0;
		}

		if(len <= 0)
			break;
		
		if(fread(buf, 8, 1, fp) != 1)
		{
			g_warning("%s data fread() Error!!!", __FUNCTION__);
			return -1;
		}
		
		DO8(ptr);
		len -= 8;
		size += 8;
	}

	if (len) do {
		memset(buf, 0x0, sizeof(buf));
		ptr = buf;
		
		if(fread(buf, 1, 1, fp) != 1)
		{
			g_warning("%s Remaining data fread() Error!!!", __FUNCTION__);
			return -1;
		}

		DO1(ptr);
	} while (--len);
	
	return crc ^ 0xffffffffL;
}

/********************* fw image header print  *************************/
void image_header_print(NF_FW_IMAGE_LIST *imglist)
{
    printf("filename [%s]\n", imglist->filename);
    printf("magic [%s]\n", imglist->fwheader.magic);
    printf("model [%s]\n", imglist->fwheader.model);
    printf("vendor [%s]\n", imglist->fwheader.vendor);
    printf("lang [%s]\n", imglist->fwheader.lang);
    printf("option [%s]\n", imglist->fwheader.option);
    printf("version [%s]\n", imglist->fwheader.version);
    printf("seq num [%d]\n", imglist->fwheader.seq);
    printf("total sector count [%d]\n", imglist->fwheader.sec_cnt);

}

//for test.. image header print
void nf_fw_imgh_print(image_header_t *img_header)
{
	time_t timestamp;

    g_print("==================================================================\n");
    g_message("ih_magic [%08x]", img_header->ih_magic);              /* Image Header Magic Number    */
    g_message("ih_hcrc  [%08x]", img_header->ih_hcrc);               /* Image Header CRC Checksum    */
	
	timestamp = (time_t)ntohl(img_header->ih_time);
	g_print("** Message: %s", ctime(&timestamp));
//    g_message("ih_time  [%08x]", img_header->ih_time);               /* Image Creation Timestamp     */
    g_message("ih_size  [%d]", fw_ntohl(img_header->ih_size));       /* Image Data Size              */
    g_message("ih_load  [%08x]", fw_ntohl(img_header->ih_load));     /* Data  Load  Address          */
    g_message("ih_ep    [%08x]", fw_ntohl(img_header->ih_ep));       /* Entry Point Address      */
    g_message("ih_dcrc  [%08x]", img_header->ih_dcrc);               /* Image Data CRC Checksum      */
    g_message("ih_os    [%x]", img_header->ih_os);                   /* Operating System             */
    g_message("ih_arch  [%x]", img_header->ih_arch);                 /* CPU architecture             */
    g_message("ih_type  [%x]", img_header->ih_type);                 /* Image Type                   */
    g_message("ih_comp  [%x]", img_header->ih_comp);                 /* Compression Type             */
    g_message("ih_name  [%s]", img_header->ih_name);                 /* Image Name                   */
    g_print("==================================================================\n");
}

/* just function for image read test*/
//#define TEST_IMAGE_NAME		"/tftpboot/_rev7/mnfs124.img"
#define TEST_IMAGE_NAME		"/tftpboot/_rev7/MNFS3.3.img"
gboolean image_read()
{
	FILE *fp=NULL;
	image_header_t imgh;

	if((fp = fopen(TEST_IMAGE_NAME, "r")) == NULL)
	{
		g_warning("file open error!!!");
		return FALSE;
	}
#if 1
	memset(&imgh, 0x0, sizeof(image_header_t));
	if(fread(&imgh ,IMG_HEADER_SIZE, 1, fp) != 1)
	{
		g_warning("fread() error!!!");
		fclose(fp);
		return FALSE;
	}

	nf_fw_imgh_print(&imgh);
#else
	NF_FW_IMAGE_LIST listimgh;
//	fseek(fp, 4, SEEK_SET);

	if(fread(&listimgh ,sizeof(NF_FW_IMAGE_LIST), 1, fp) != 1)
	{
		g_warning("fread() error!!!");
		fclose(fp);
		return FALSE;
	}

	image_header_print(&listimgh);
#endif

}

void hexa_print(guchar *dataBuf, guint offs)
{
    gint i;

    for (i = 0; i < 2048; i += 16) {
        g_print("0x%08x: %02x %02x %02x %02x %02x %02x %02x "
                "%02x %02x %02x %02x %02x %02x %02x %02x %02x\n",
                (guint) (offs + i),  dataBuf[i],
                dataBuf[i+1], dataBuf[i+2],
                dataBuf[i+3], dataBuf[i+4],
                dataBuf[i+5], dataBuf[i+6],
                dataBuf[i+7], dataBuf[i+8],
                dataBuf[i+9], dataBuf[i+10],
                dataBuf[i+11], dataBuf[i+12],
                dataBuf[i+13], dataBuf[i+14],
                dataBuf[i+15]);

    }
}

