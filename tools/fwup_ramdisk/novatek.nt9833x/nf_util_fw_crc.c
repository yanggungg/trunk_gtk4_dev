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
#include "nf_util_nandinfo.h"
#include "nf_util_fw_crc.h"
#include "nf_util_flash.h"
#include "nf_util_fw.h"

#include "nf_util_fw_crc_tbl.c"

#define DO1(buf) crc = crc_table[((int)crc ^ (*buf++)) & 0xff] ^ (crc >> 8);
#define DO2(buf)  DO1(buf); DO1(buf);
#define DO4(buf)  DO2(buf); DO2(buf);
#define DO8(buf)  DO4(buf); DO4(buf);

gulong fwup_chk_crc(gulong crc, gint mtd_num, guint len, gboolean is_header, gint img_type, gint prgt_type)
{
	#if defined(NF_FW_TURNING_CRC_CHECK)
		guchar dataBuf[NAND_ERASE_SIZE] = {0,};
	#else
		guchar dataBuf[NAND_LARGE_BLOCK_SIZE_PAGE] = {0,};
	#endif
	guchar oobBuf[NAND_LARGE_BLOCK_SIZE_OOB] = {0,};
	guchar *ptr=NULL;
	guint crc_read_cnt=0, offs=0, actual_len=0;
	gboolean state=TRUE, block_state=FALSE, remain_read_state=FALSE;
	gint filesys_page_cnt=0, tot_blk_cnt=0, cur_blk_cnt=0, cur_len=0, remain=0;
	
	crc = crc ^ 0xffffffffL;
	
	///////////////////////////////////////////////////
	/**
		Bug Fix... 20120302
		Actual Len is Real Filesize
		len is crc check len!!
	**/
//  g_message("%s mtd_num[%d] len[%d] is_header[%d] type[%d]", __FUNCTION__, mtd_num, len, is_header, img_type);

	if(is_header)
		actual_len = (len + sizeof(image_header_t));        // Actual Len.. To remain len calculate
	else
		actual_len = len;
		
	if((actual_len % NAND_ERASE_SIZE) == 0)
		tot_blk_cnt = (gint)(actual_len / NAND_ERASE_SIZE);
	else
	{
		tot_blk_cnt = (gint)((actual_len / NAND_ERASE_SIZE) + 1);
		
		#if defined(NF_FW_TURNING_CRC_CHECK)
			remain = (gint)(actual_len % NAND_ERASE_SIZE);
		#else
			remain = (gint)(actual_len % NAND_LARGE_BLOCK_SIZE_PAGE);
		#endif
		if(remain < 8)
			remain_read_state = TRUE;
	}       
	///////////////////////////////////////////////////
	
	while (len >= 8)
	{
		if(img_type == NF_FW_TYPE_FILESYS)
		{
			if((cur_len % 0x100000) == 0)       // 1M
				g_message("%s Crc Check Dubug .. Current[%d]", __FUNCTION__, cur_len);
		}       
		
		if((cur_len % NAND_ERASE_SIZE) == 0)
		{
			cur_blk_cnt++;
			#if 0
				g_usleep(33000);
			#else
				g_usleep(3300);
			#endif
		}
		else
		{
			if(block_state == FALSE)
			{
				if(len < NAND_ERASE_SIZE)
				{
					cur_blk_cnt++;
				}
				block_state = TRUE;
			}
		}

		#if defined(NF_FW_TURNING_CRC_CHECK)
		if((crc_read_cnt % NAND_ERASE_SIZE) == 0)
		#else
		if((crc_read_cnt % NAND_LARGE_BLOCK_SIZE_PAGE) == 0)
		#endif
		{
			memset(dataBuf, 0x0, sizeof(dataBuf));
			#if defined(NF_FW_TURNING_CRC_CHECK)
			if(nf_flash_read_block((gint)mtd_num, offs, dataBuf) == 0)
			#else
			if(nf_flash_read((gint)mtd_num, offs, 0, dataBuf, NULL) == 0)
			#endif
			{
				g_warning("%s Nand Flash Read Error!!!", __FUNCTION__);
				return crc ^ 0xffffffffL;
			}

			if(state)
			{
				if(is_header)
				{
					ptr = dataBuf + IMAGE_HEADER_SIZE;
					crc_read_cnt += IMAGE_HEADER_SIZE;
				}
				else
				{
					ptr = dataBuf;
					crc_read_cnt = 0;
				}

				state = FALSE;
			}
			else
			{
				ptr = dataBuf;
				crc_read_cnt = 0;
			}

			#if defined(NF_FW_TURNING_CRC_CHECK)
				offs += NAND_ERASE_SIZE;
			#else
				offs += NAND_LARGE_BLOCK_SIZE_PAGE;
			#endif
		}

		DO8(ptr);
		len -= 8;
		crc_read_cnt +=8;
		cur_len += 8;

		// g_usleep(0);
	}

	if (len) do {

		g_message("Remain Length CRC Calculate.. Len[%d]", len);

		if(remain_read_state == TRUE)
		{
			g_message("You Must Remainig Data Read!!! Remain Len[%d]", len);

			if(nf_flash_read((gint)mtd_num, offs, 0, dataBuf, NULL) == 0)
			{
				g_warning("%s Nand Flash Read Error!!! Mtd[%d] Offset[0x%08x]", __FUNCTION__, mtd_num, offs);
				return crc ^ 0xffffffffL;
			}

			ptr = dataBuf;
			remain_read_state = FALSE;
		}

		DO1(ptr);

		g_usleep(3300);

	} while (--len);

	return crc ^ 0xffffffffL;
}

gulong header_crc_check(gulong crc, guchar *buf, guint len)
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

gulong data_crc_check(gulong crc, FILE *fp, guint len, gint img_type)
{
	guchar buf[8]={0,}, *ptr=NULL;
	gint filesys_page_cnt=0;
	gulong tot_rd_len=0;
	glong cur_offs=0;

	crc = crc ^ 0xffffffffL;
	while (len >= 8)
	{
		memset(buf, 0x0, sizeof(buf));
		ptr = buf;

		if(fread(buf, 8, 1, fp) != 1)
		{
			g_warning("%s data fread() Error!!!", __FUNCTION__);
			break;
		}

		DO8(ptr);
		len -= 8;
		tot_rd_len+=8;
	}

	if (len) do {
		g_message("%s remain len write[%d]", __FUNCTION__, len);
		memset(buf, 0x0, sizeof(buf));
		ptr = buf;

		if(fread(buf, 1, 1, fp) != 1)
		{
			g_warning("%s Remaining data fread() Error!!!", __FUNCTION__);
			break;
		}

		DO1(ptr);
	} while (--len);

	return crc ^ 0xffffffffL;
}

