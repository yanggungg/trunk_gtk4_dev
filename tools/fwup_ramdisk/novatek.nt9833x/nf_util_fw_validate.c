#include <unistd.h>
#include <string.h>
#include <fcntl.h>      //for open
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <arpa/inet.h>

#include <glib.h>

#include "nf_util_image_header.h"
#include "nf_util_fw_validate.h"
#include "nf_param_app.h"
#include "fwup_host.h"
#include "nf_util_fw.h"

gboolean nf_fw_file_validate_check(const gchar *img_filename)
{
	FILE *fp=NULL;
	gint ret=0;
	guint i=0;
	gulong size=0, cur_offset=0, crc_offset=0;
	glong end_magic_offset=0, start_offs=0;
	gchar crc_header_chk[IMAGE_HEADER_SIZE]={0,};
	gchar magic_e_buf[5]={0, };
	struct stat f_stat;

	NF_FW_IMAGE_LIST imglist;
	NF_FW_IMAGE_LIST_TABLE img_list_table[IMAGE_TABLE_MAX_NUM];

	g_return_val_if_fail(img_filename != NULL, 0);

	//image file name length check
	if (strlen(img_filename) > FW_UPGRADE_MAX_BUFFER) {
		printf("[%s] Img Name Len = %d Fail\n", __FUNCTION__, strlen(img_filename));
		return FALSE;
	}

	//file exist check  
	if (stat(img_filename, &f_stat) == -1) {
		printf("[%s] Find File Name = %s Fail\n", __FUNCTION__, img_filename);
		return FALSE;
	}

	if (f_stat.st_size < (glong)IMAGE_HEADER_SIZE) {
		printf("[%s] File Name = %s File Size = %ld Fail\n",
				__FUNCTION__, img_filename, f_stat.st_size);
		return FALSE;
	}

	printf("[%s] File Name = %s File Size = %ld\n", __FUNCTION__, img_filename, f_stat.st_size);

	//image file open   
	fp = fopen(img_filename, "r");
	if (fp == NULL) {
		printf("[%s] File Name = %s Open Fail\n", __FUNCTION__, img_filename);
		return FALSE;
	}

	fseek(fp, f_stat.st_size - (glong)sizeof(img_list_table), SEEK_CUR);
	if (fread(&img_list_table, sizeof(img_list_table), 1, fp) != 1) {
		printf("[%s] Read Tail Info Fail\n", __FUNCTION__);
		fclose(fp);
		return FALSE;
	}

	fseek(fp, 0, SEEK_SET);     // return to 0 file pointer

	memset(&imglist, 0x0, FW_LIST_SIZE);
	if ((ret = (gint)fread(&imglist, (size_t)FW_LIST_SIZE, 1, fp)) != 1) {
		printf("[%s] Read Header Info FAil ret = %d\n", __FUNCTION__, ret);
		fclose(fp);
		return FALSE;
	}

	//////////////////// Start Magic Check ////////////////////
	if (strcmp(imglist.fwheader.magic, FW_UPGRADE_NF_MAGIC_S) != 0) {
		printf("[%s] Magic Name = %s Fail\n", __FUNCTION__, imglist.fwheader.magic);
		fclose(fp);
		return FALSE;
	} else {
		printf("[%s] Magic Name = %s Ok\n", __FUNCTION__, imglist.fwheader.magic);
	}

#if 1
	/************************* F/W Version Check ***************************/
	{
		gchar *fw_version=NULL;
		gchar *contents = NULL;
		gsize  length = 0;
		gchar *ret;
		GError *error = NULL;

	printf("%s line%d\n", __FUNCTION__, __LINE__);
#if 0
		if (!g_file_get_contents(FILE_PROC_CMDLINE, &contents, &length, &error) == 0) {
			printf("[%s] %s Fail\n", __FUNCTION__, error->message);
			g_error_free (error);

	printf("%s line%d\n", __FUNCTION__, __LINE__);
			if (contents != NULL) {
				g_free(contents);
			}

			return 0;
		}

	printf("%s line%d\n", __FUNCTION__, __LINE__);
		if (contents != NULL) {
			fw_version = strstr(contents, "fw_prodect=");
			if (fw_version != NULL) {
				fw_version += 11;
			}
		}

		if (strncmp(fw_version, imglist.fwheader.version, 5) != 0) {
			printf("[%s] Fw Version = %s Fail\n", __FUNCTION__, imglist.fwheader.version);

			if (contents != NULL) {
				g_free(contents);
			}

			fclose(fp);

			return FALSE;
		}
	printf("%s line%d\n", __FUNCTION__, __LINE__);
#endif
		if (contents != NULL) {
			g_free(contents);
		}
	}
#endif

	////////////////////    CRC Check ////////////////////
	rewind(fp);     //move file pointer to 0
	fseek(fp, FW_LIST_SIZE, SEEK_CUR);  //move file pointer to u-boot start

	for (i = 0; i < imglist.fwheader.sec_cnt; i++)  {
		image_header_t crc_chk_imh;
		guint checksum=0, ret_checksum=0, data_len=0;
		gint img_type=0;

		//1. header crc check
		memset(&crc_chk_imh, 0x0, IMAGE_HEADER_SIZE);
		if (fread(&crc_chk_imh, IMAGE_HEADER_SIZE, 1, fp) != 1) {
			printf("[%s] CRC Header Read Fail\n", __FUNCTION__);
			fclose(fp);
			return FALSE;
		}

		nf_fw_imgh_print(&crc_chk_imh);
		printf("[%s] Header CRC Check Image Name = %s\n", __FUNCTION__, crc_chk_imh.ih_name);

		checksum = ntohl(crc_chk_imh.ih_hcrc);
		crc_chk_imh.ih_hcrc = htonl(0);

#if 0
		ret_checksum = header_crc_check(0, (guchar*)&crc_chk_imh, IMAGE_HEADER_SIZE);
		if (ret_checksum != checksum) {
			printf("[%s] checksum = %08x ret_checksum = %08x Fail\n", __FUNCTION__, checksum, ret_checksum);
			fclose(fp);
			return FALSE;
		} else {
			printf("[%s] checksum = %08x ret_checksum = %08x Ok\n", __FUNCTION__, checksum, ret_checksum);
		}
#endif

		// 2. data crc check
		printf("[%s] imglist.fwheader.sec_header[%d].ih_size = %d\n", __FUNCTION__, i, ntohl(imglist.fwheader.sec_header[i].ih_size));

		data_len = img_list_table[i].crc_check_len;
		checksum = img_list_table[i].checksum;
		img_type=img_list_table[i].img_type;

#if 0
		ret_checksum = data_crc_check(0, fp, data_len, img_type);
		if (ret_checksum != checksum) {
			printf("[%s] checksum = %08x ret_checksum = %08x Fail\n", __FUNCTION__, checksum, ret_checksum);
			fclose(fp);
			return FALSE;
		} else {
			printf("[%s] checksum = %08x ret_checksum = %08x Ok\n", __FUNCTION__, checksum, ret_checksum);
		}
#endif
	}

	//////////////////// End Magic Check ////////////////////
	for (i = 0; i < imglist.fwheader.sec_cnt; i++) {
		if (i == 0) {
			end_magic_offset = (glong)(FW_LIST_SIZE + IMAGE_HEADER_SIZE
								+ fw_ntohl(imglist.fwheader.sec_header[i].ih_size));
		} else {
			end_magic_offset += (glong)(IMAGE_HEADER_SIZE + fw_ntohl(imglist.fwheader.sec_header[i].ih_size));
		}
	}

	fseek(fp, start_offs, SEEK_SET);                        //offset to 0   == rewind(fp)   
	fseek(fp, end_magic_offset, SEEK_CUR);      //move offset to end maigs's start location

	//you must read 4byte.. otherwise it excesses filesize
	if (fread(magic_e_buf, sizeof(magic_e_buf) - 1, 1, fp) != 1) {
		printf("[%s] buffer = %s End Magic Fail\n", __FUNCTION__, magic_e_buf);
		fclose(fp);
		return FALSE;
	}

	if (strncmp(magic_e_buf, FW_UPGRADE_NF_MAGIC_E, 4) != 0) {
		printf("[%s] End Magic Name = %s Fail\n", __FUNCTION__, magic_e_buf);
		fclose(fp);
		return FALSE;
	} else {
		printf("[%s] End Magic Name = %s Ok\n", __FUNCTION__, magic_e_buf);
	}

	fclose(fp);

	return TRUE;
}

