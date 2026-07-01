#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>	//for mmap
#include <fcntl.h>		//for open
#include <unistd.h>		//for lseek
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>		//for opendir
#include <sys/mount.h>
#include <libgen.h>
#include <arpa/inet.h>

#include <glib.h>

#include "nf_util_image_header.h"
#include "nf_param_app.h"
#include "nf_util_nandinfo.h"
#include "fwup_host.h"
#include "nf_util_fw_prgt.h"
#include "nf_util_fw.h"
#include "nf_util_fw_crc.h"

#define FW_UPGRADE_LIST_SIZE				sizeof(NF_FW_IMAGE_LIST)
#define FW_UPGRADE_IMG_HEADER_SIZE			sizeof(image_header_t)

#define NF_FW_TURNING_CRC_CHECK				// 20121113

#define FILE_PROC_CMDLINE               "/proc/cmdline"

/*
	Extern Function Definition
*/
extern gboolean nf_flash_erase(gint mtd_block_num, cb_flash_fxn_t cb_func, gpointer context);
extern gboolean nf_flash_fw_write(gint mtd_block_num, FILE* fp, glong data_len, gboolean autoplace,
							gboolean writeoob, cb_flash_fxn_t cb_func, gpointer context);


/**
	@brief                          firmware upgrade
	@param[in]  fw_filename			firmware filename
	@return     gboolean            %TRUE on success, %FALSE if an error occurred
*/
gboolean nf_fw_start_upgrade(gchar *fw_filename, guint fwup_status)
{
	FILE *fp=NULL;
	glong data_len=0, crc_check_len=0, offset=0, next_offset=0;
	glong offset_uboot=0, data_len_uboot=0;
	gint i=0, autoplace=0, writeoob=0, ret=0, is_first=0, img_type=0;
	gboolean is_ping = FALSE, is_uboot_up=FALSE;
	NF_FW_IMAGE_LIST file_imglist, nand_imglist;
	struct stat f_stat;
	guint *ptr=NULL, ping_seq=0, pong_seq=0, checksum=0;
	char mtddev[NAND_LARGE_BLOCK_SIZE_OOB] = {0,};
	gchar end_magic_buf[FW_UPGRADE_MAX_MAGIC_BUF]={0,};
	NF_FW_IMAGE_LIST_TABLE img_list_table[IMAGE_TABLE_MAX_NUM];
	gint uboot_img_list_table_index=0;

	g_return_val_if_fail(fw_filename != NULL, 0);

	if (stat(fw_filename, &f_stat) == -1) {
		printf("[%s] Find Filename = %s Fail\n", __FUNCTION__, fw_filename);
		return FALSE;
	}

	fp = fopen(fw_filename, "r");
	if (fp == NULL) {
		printf("[%s] Image Name = %s Open Fail\n", __FUNCTION__, fw_filename);
		return FALSE;
	}
	
	fseek(fp, f_stat.st_size - (glong)sizeof(img_list_table), SEEK_CUR);

	//read tail size
	if (fread(&img_list_table, sizeof(img_list_table), 1, fp) != 1)	{
		printf("[%s] Read Tail Info Fail\n", __FUNCTION__);
		goto nf_fw_upgrade_fail;
	}

	fseek(fp, 0, SEEK_SET);		// return to 0 file pointer
	
	memset(&file_imglist, 0x0, FW_UPGRADE_LIST_SIZE);

	//move fp -> FW_UPGRADE_LIST_SIZE == cur fp ==>uboot
	if (fread(&file_imglist, FW_UPGRADE_LIST_SIZE, 1, fp) != 1) {
		printf("[%s] Read File Image Fail\n", __FUNCTION__);
		goto nf_fw_upgrade_fail;
	}

	/************************* Start Magic Check ***************************/
	if (strncmp(file_imglist.fwheader.magic, FW_UPGRADE_NF_MAGIC_S, sizeof(file_imglist.fwheader.magic)) != 0) {
		printf("[%s] Magic Name = %s Fail\n", __FUNCTION__, file_imglist.fwheader.magic);
		goto nf_fw_upgrade_fail;
	} else {
		printf("[%s] Magic Name = %s Ok\n", __FUNCTION__, file_imglist.fwheader.magic);
	}

	printf("[%s] Writing FW to Nand Start\n", __FUNCTION__);

	#if 0
		if((fwup_status == NF_FWUP_STATUS_UPGRADE_NET) 
		 || (fwup_status) == NF_FWUP_STATUS_NET_FAIL)) {
			fwup_set_app_param_fwup_status(NF_FWUP_STATUS_NET_FAIL);
		} else {
			fwup_set_app_param_fwup_status(NF_FWUP_STATUS_RAM_FAIL);
		}
	#endif

	/************************* FW File Write ***************************/
	printf("[%s] Total sec_cnt = %d\n", __FUNCTION__, file_imglist.fwheader.sec_cnt);
	
	for (i = 0; i < (gint)file_imglist.fwheader.sec_cnt; i++) {
		gint mtd_num=0, img_type=0, is_header_write=0;
		guint crc_check_len=0;
		gshort prgt_type=0;
	
		mtd_num = img_list_table[i].ping_mtd_num;
		
		#if defined(ENABLE_LOADER_WRITE)
			if (mtd_num > FW_UPGRADE_MAX_MTD_NUM) {
				printf("[%s]  mtd_num = %d Fail\n", __FUNCTION__, mtd_num);
					goto nf_fw_upgrade_fail;
			}
		#else
			if ((mtd_num == FW_UPGRADE_UBL_MTD_NUM) || (mtd_num > FW_UPGRADE_MAX_MTD_NUM)) {
				printf("[%s]  mtd_num = %d Fail\n", __FUNCTION__, mtd_num);
					goto nf_fw_upgrade_fail;
			}
		#endif

		if (img_list_table[i].img_type == NF_FW_TYPE_UBOOT) {
			offset_uboot=ftell(fp);
			uboot_img_list_table_index = i;
		}


		#if 0	// For Debugging
			{
				image_header_t imgh;
				char aaa[64]= {0, };

				int tmp1=0, len=0;

				tmp1=ftell(fp);
				memset(&imgh, 0x0, sizeof(image_header_t));

				if (fread(&imgh, sizeof(imgh), 1, fp) != 1) {
					printf("[%s] line%d image header read fail..\n", __FUNCTION__, __LINE__);
				}

				fseek(fp, tmp1, SEEK_SET);		// return to 0 file pointer

				nf_fw_print_imgh(&imgh);

				memcpy(aaa, &imgh, sizeof(aaa));
				for (len=0; len<sizeof(imgh); len+= 16) {
					g_print("%02x %02x %02x %02x %02x %02x %02x "
							"%02x %02x %02x %02x %02x %02x %02x %02x %02x\n",
							aaa[len],
							aaa[len+1], aaa[len+2],
							aaa[len+3], aaa[len+4],
							aaa[len+5], aaa[len+6],
							aaa[len+7], aaa[len+8],
							aaa[len+9], aaa[len+10],
							aaa[len+11], aaa[len+12],
							aaa[len+13], aaa[len+14],
							aaa[len+15]);

				}

			}
		#endif

		data_len = (glong)img_list_table[i].data_len;
		autoplace = (glong)img_list_table[i].autoplace;
		writeoob = 	(glong)img_list_table[i].writeoob;
		
		if (img_list_table[i].img_type > FW_UPGRADE_MAX_IMG_TYPE_NUM) {
			printf("[%s] img_type = %d Fail\n", __FUNCTION__, img_list_table[i].img_type);
			goto nf_fw_upgrade_fail;
		}

		prgt_type = (gshort)(img_list_table[i].img_type + 1);		/* +1 means " not match tool type" */

		if (img_list_table[i].is_header_write == 0) {
			fseek(fp, FW_UPGRADE_IMG_HEADER_SIZE, SEEK_CUR);
		}

		/* first mtd erase */
		if ((nf_flash_erase(mtd_num, NULL, NULL)) != TRUE) {
			printf("[%s] mtd_num = %d Erase Fail\n", __FUNCTION__, mtd_num);
			goto nf_fw_upgrade_fail;
		}

		//write data to nand flash
		printf("[%s] FW File = %s Write.. length %d\n", __FUNCTION__, file_imglist.fwheader.sec_header[i].ih_name, data_len);
	
		if (mtd_num == FW_UPGRADE_FILESYS_PING_MTD_NUM) {
			#if 0
				if ((nf_flash_fw_write(mtd_num, fp, data_len, autoplace, writeoob, NULL, NULL)) != TRUE) {
					printf("[%s] Image = %s Write Fail\n", __FUNCTION__, file_imglist.fwheader.sec_header[i].ih_name);
					goto nf_fw_upgrade_fail;
				}
			#else
				extern int nf_util_nandwrite(FILE *fp, int blk_mtd, unsigned long data_len);
				nf_util_nandwrite(fp, mtd_num, data_len);
			#endif
		}
		else {
			if ((nf_flash_fw_write(mtd_num, fp, data_len, autoplace, writeoob, NULL, NULL)) != TRUE) {
				printf("[%s] Image = %s Write Fail\n", __FUNCTION__, file_imglist.fwheader.sec_header[i].ih_name);
				goto nf_fw_upgrade_fail;
			}
		}

		checksum = img_list_table[i].checksum;
		img_type = img_list_table[i].img_type;

		/* uboot upgrade check */
		if (img_type == NF_FW_TYPE_UBOOT) {
			is_uboot_up = TRUE;
		}

		crc_check_len = img_list_table[i].crc_check_len;
		is_header_write = img_list_table[i].is_header_write;
	}

	if(fwup_status != NF_FWUP_STATUS_UPGRADE_FACTORY) {
		if((fwup_status == NF_FWUP_STATUS_UPGRADE_NET) 
			 || (fwup_status == NF_FWUP_STATUS_NET_FAIL)) {
			fwup_set_app_param_fwup_status(NF_FWUP_STATUS_UPGRADE_NET_FAIL);
		} else {
			fwup_set_app_param_fwup_status(NF_FWUP_STATUS_UPGRADE_RAM_FAIL);
		}
	}
	
	/************************* END Magic Check ***************************/
	/* last.. end magic check */
	offset = ftell(fp);

	//read tail size
	if (fread(end_magic_buf, FW_UPGRADE_MAX_MAGIC_BUF, 1, fp) != 1) {
		printf("[%s] End Magic Buf Read Fail\n", __FUNCTION__);
		goto nf_fw_upgrade_fail;
	}
	
	if (strncmp(end_magic_buf, FW_UPGRADE_NF_MAGIC_E, FW_UPGRADE_MAX_MAGIC_BUF)) {
		printf("[%s] End Magic Buf = %s Fail\n", __FUNCTION__, end_magic_buf);
		goto nf_fw_upgrade_fail;
	} else {
		printf("[%s] End Magic Buf = %s Ok\n", __FUNCTION__, end_magic_buf);
	}

	printf("[%s] Writing FW to Nand End\n", __FUNCTION__);
	
	/************************* Finish Check ***************************/
	/*
	   FW_UPGRADE_LIST_SIZE copy..
	*/
	memset(&nand_imglist, 0x0, FW_UPGRADE_LIST_SIZE);
	memcpy(&nand_imglist, &file_imglist, FW_UPGRADE_LIST_SIZE);	

	/*
		To Do ==> seqence number update
	*/
	printf("[%s] Sequence Number Update\n", __FUNCTION__);
	ret = nf_fw_set_seq(&ping_seq, &pong_seq, is_first, &nand_imglist);
	if (ret == 0) {
		goto nf_fw_upgrade_fail;
	}

	/*
		 Setting Update variable 
	*/
	if (is_uboot_up) {
		if (nf_fw_update_uboot(fp, offset_uboot, img_list_table, uboot_img_list_table_index) != TRUE) {
			g_warning("%s Updata Upgrade Fail!!!", __FUNCTION__);
			goto nf_fw_upgrade_fail;
		}
	}

	/*
		Setting App Param
	*/
	if(fwup_status != NF_FWUP_STATUS_UPGRADE_FACTORY) {
		if (nf_fw_set_app_param() != TRUE) {
			/* share update variable */
			printf("[%s] App Param Write Fail\n", __FUNCTION__);
			goto nf_fw_upgrade_fail;
		}
	}

	printf("[%s] Firmware Upgrade End\n", __FUNCTION__);
	
	fclose(fp);
	return TRUE;

nf_fw_upgrade_fail:
	fclose(fp);
	return FALSE;
}

gboolean nf_fw_set_app_param(void)
{
	NF_SYSMAN_APP_PARAM app_param;
	gchar tmp_key[256]={0,};

	if (fwup_get_app_param(&app_param) != TRUE ) {
		printf("[%s] Get App Param Fail\n", __FUNCTION__);
		return FALSE;
	}

	app_param.is_upgrade = 1;
	
	if (fwup_set_app_param(&app_param) != TRUE) {
		printf("[%s] Set App Param Fail\n", __FUNCTION__);
		return FALSE;
	}

	return TRUE;
}

/** 
    @brief							Update Uboot
    @return     gboolean            %TRUE on success, %FALSE if an error occurred
*/
gboolean nf_fw_update_uboot(FILE *fp, glong offset_uboot, NF_FW_IMAGE_LIST_TABLE *img_list_table, gint table_index)
{
	gboolean ret=FALSE;
	image_header_t imgh;
	glong data_len=0;
	gint autoplace=0, writeoob=0;

	printf("[%s] Uboot Upgrade Start\n", __FUNCTION__);
	fseek(fp, offset_uboot, SEEK_SET);

	memset(&imgh, 0x0, FW_UPGRADE_IMG_HEADER_SIZE);

	if (fread((char *)&imgh, FW_UPGRADE_IMG_HEADER_SIZE, 1, fp) != 1) {
		printf("[%s] Uboot Data Read Fail", __FUNCTION__);
		goto nf_fw_upgrade_fail;
	}

	data_len = (glong)img_list_table[table_index].data_len;
	autoplace = (glong)img_list_table[table_index].autoplace;
	writeoob = 	(glong)img_list_table[table_index].writeoob;

	if (nf_flash_erase(FW_UPGRADE_UBOOT_MTD_NUM, NULL, NULL) == 0) {
		printf("[%s] Nand Erase Fail\n", __FUNCTION__);
		return FALSE;
	}

	if ((nf_flash_fw_write(FW_UPGRADE_UBOOT_MTD_NUM, fp, data_len, autoplace, writeoob, NULL, NULL)) != TRUE) {
		printf("[%s] Uboot Write Fail\n", __FUNCTION__);
		return FALSE;
	}
	
	printf("[%s] Uboot Upgrade End\n", __FUNCTION__);

	return TRUE;

nf_fw_upgrade_fail:
	return FALSE;
}

/** 
    @brief                          do crc check after read from nand 
    @param[in]  img_fliename        upgrade image filename
    @return     gboolean            %TRUE on success, %FALSE if an error occurred
    
    firmware image sector ==> [header][uboot][kernel][dsp][filesys][end magic]
*/
gboolean nf_fw_crc_check(gint mtd_num, guint file_checksum, guint filesize, gint img_type, gint prgt_type, gboolean is_header_write)
{
	guint checksum=0;

	checksum = (guint)fwup_chk_crc(0, mtd_num, filesize, is_header_write, img_type, prgt_type);

	if(checksum !=  file_checksum)
	{
		g_warning("%s CRC Error!!! Checksum Nand[%08x] Checksum File[%08x]\n",
				   __FUNCTION__, fw_ntohl(checksum),  file_checksum);
		return FALSE;
	}

	return TRUE;
}

/**
	@brief                          update sequence number
	@param[in]  ping_seq			ping sequence number
	@param[in]  pong_seq			pong sequence number
	@return     gboolean            %TRUE on success, %FALSE if an error occurred
*/
gboolean nf_fw_set_seq(guint *ping_seq, guint *pong_seq, gint is_first, NF_FW_IMAGE_LIST *nand_imglist)
{
	NF_FW_IMAGE_LIST imglist;
	gboolean ret=FALSE;
	guchar dataBuf[FW_UPGRADE_NAND_PAGE_SIZE] = {0,};
	guchar oobBuf[FW_UPGRADE_NAND_OOB_SIZE] = {0,};

	ret = nf_flash_erase(FW_UPGRADE_MTD_PING_NUM, NULL, NULL);
	if (ret == 0) {
		printf("[%s] Nand Erase Fail\n", __FUNCTION__);
		return FALSE;
	}
	
	strcpy(nand_imglist->fwheader.magic , "ITXS");
	nand_imglist->fwheader.seq = 0xffffffff;
	memcpy(dataBuf, (void*)nand_imglist, FW_UPGRADE_LIST_SIZE);
	
	ret = nf_flash_page_write(FW_UPGRADE_MTD_PING_NUM, 0, dataBuf, oobBuf, 0,0);
	if (ret == 0) {
		printf("[%s] Nand Write Fail\n", __FUNCTION__);
		return FALSE;
	}
	
	// sequence verify...
	memset(dataBuf, 0x0, FW_UPGRADE_NAND_PAGE_SIZE);
	ret = nf_flash_read(FW_UPGRADE_MTD_PING_NUM, 0, 0,dataBuf, oobBuf);
	if (ret == 0) {
		printf("[%s] Nand Read Fail\n", __FUNCTION__);
		return FALSE;
	}

	memset(&imglist, 0x0, FW_UPGRADE_LIST_SIZE);
	memcpy(&imglist, dataBuf, FW_UPGRADE_LIST_SIZE);
	*ping_seq = imglist.fwheader.seq;

	return TRUE;
}

#if 1
//for test.. image header print
void nf_fw_print_imgh(image_header_t *img_header)
{
	g_print("==================================================================\n");
	g_message("ih_magic [%08x]", img_header->ih_magic);              /* Image Header Magic Number    */
	g_message("ih_hcrc  [%08x]", img_header->ih_hcrc);               /* Image Header CRC Checksum    */
	g_message("ih_time  [%08x]", img_header->ih_time);               /* Image Creation Timestamp     */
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
#endif

/*EOF*/
