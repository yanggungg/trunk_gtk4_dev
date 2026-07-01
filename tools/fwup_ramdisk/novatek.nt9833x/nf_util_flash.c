#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <getopt.h>
#include <stdarg.h>
#include <stdint.h>
#include <libgen.h>
#include <time.h>

#include <sys/types.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mount.h>
#include <sys/mman.h>

#include <asm/types.h>	

#include <glib.h>

#include "nf_util_image_header.h"
#include "nf_param_app.h"
#include "fwup_host.h"
#include "nf_util_fw.h"
#include "nf_util_fw_prgt.h"
#include "nf_util_nandinfo.h"
#include "nf_util_flash.h"

/*
   Gloval Function Definition
*/
#if 0
gboolean nf_flash_write(gint mtd_block_num, gchar *img_path, gboolean autoplace, gboolean writeoob, 
			    cb_flash_fxn_t cb_func, gpointer context);
gboolean nf_flash_erase(gint mtd_block_num, cb_flash_fxn_t cb_func, gpointer context);
gboolean nf_flash_dump(gint mtd_block_num, gchar* dump_path );
gboolean nf_flash_read_block(gint mtd_block_num, guint offs, guchar* dataBuf);
gboolean nf_flash_fw_write(gint mtd_block_num, FILE* fp, glong data_len, gboolean autoplace,
							gboolean writeoob, cb_flash_fxn_t cb_func, gpointer context);

gboolean nf_flash_fw_yaffs_write(gint mtd_block_num, FILE* fp, glong data_len, gboolean autoplace,
							gboolean writeoob, cb_flash_fxn_t cb_func, gpointer context);
#endif

//#define DEBUG_NF_FLASH_PROG 
static struct nand_oobinfo none_oobinfo = {
	.useecc = MTD_NANDECC_OFF,
};

static guchar _readbuf[NAND_LARGE_BLOCK_SIZE_PAGE];
static guchar _oobbuf[NAND_LARGE_BLOCK_SIZE_OOB];

static guchar _writebuf[NAND_LARGE_BLOCK_SIZE_PAGE];
static guchar _oobreadbuf[NAND_LARGE_BLOCK_SIZE_OOB];

static struct nand_oobinfo autoplace_oobinfo = {
	.useecc = MTD_NANDECC_AUTOPLACE
};

NF_UTIL_FLASH_PROGRESS _flash_prog;


/** extern function definition **/
extern void nf_fw_cb_func(NF_UTIL_FLASH_PROGRESS *data, gpointer context);
ssize_t pread(int fd, void *buf, size_t count, off_t offset);
ssize_t pwrite(int fd, const void *buf, size_t count, off_t offset);

/**
	@brief							flash erase
	@param[in]	mtd_block_num		mtd block number
	@return		gboolean			%TRUE on success, %FALSE if an error occurred
*/
gboolean nf_flash_erase(gint mtd_block_num, cb_flash_fxn_t cb_func, gpointer context)
{
	mtd_info_t meminfo;
	gint fd;
	erase_info_t erase;
	gint isNAND, bbtest=1;
	gint quiet = 0;
	gchar mtd_device[FLASH_BUF_MAX_LEN]={0,};
	gint tot_block_cnt=0;
	gboolean cb_func_is_null=FALSE;
	NF_UTIL_FLASH_PROGRESS temp;
	guint mtdoffset=0, mtdoffset_end=0;
	
	memset(&_flash_prog, 0, sizeof(_flash_prog));
	
	if(cb_func == NULL)
		cb_func_is_null = TRUE;
	else
		cb_func_is_null = FALSE;

	g_return_val_if_fail(mtd_block_num < MAX_MTD_PARTION_CNT && mtd_block_num >=0, 0);
	
	sprintf(mtd_device,"/dev/mtd%d", mtd_block_num);

	g_message("%s mtd_device : [%s]", __FUNCTION__, mtd_device);

	if ((fd = open(mtd_device, O_RDWR)) < 0) {
		_flash_prog.state = NF_UTIL_FLASH_PRGT_ERASE_FAIL;
		
		g_warning("%s Flash Device Open Error.. mtd_device [%s]", __FUNCTION__, mtd_device);
		return FALSE;
	}

	if (ioctl(fd, MEMGETINFO, &meminfo) != 0) {
		_flash_prog.state = NF_UTIL_FLASH_PRGT_ERASE_FAIL;
		
		g_warning("%s mtd_device [%s]: unable to get MTD device info", __FUNCTION__, mtd_device);
		return FALSE;
	}

	if(mtdoffset_end == 0)
		mtdoffset_end = meminfo.size;

	erase.length = meminfo.erasesize;
	isNAND = meminfo.type == MTD_NANDFLASH ? 1 : 0;

	tot_block_cnt=(gint)(mtdoffset_end/meminfo.erasesize);
	_flash_prog.tot_block_cnt = (guint)tot_block_cnt;
	
	for (erase.start = mtdoffset; erase.start < mtdoffset_end; 
			erase.start += meminfo.erasesize, _flash_prog.cur_block_cnt++)
	{
		if(_flash_prog.cur_block_cnt == 0)
			_flash_prog.state = NF_UTIL_FLASH_PRGT_ERASE_BEGIN;
		else if(_flash_prog.cur_block_cnt !=0 && _flash_prog.cur_block_cnt <_flash_prog.tot_block_cnt)
			_flash_prog.state = NF_UTIL_FLASH_PRGT_ERASE_RUN;

		if(!cb_func_is_null)
			cb_func(&temp, NULL);
		
		if (bbtest)
		{
			loff_t offset = erase.start;
			gint ret = ioctl(fd, MEMGETBADBLOCK, &offset);

			if (ret > 0)
			{
				if (!quiet)
					g_warning("\n %s function\nSkipping bad block at 0x%08x block num [%d]\n",
						   		__FUNCTION__, erase.start, _flash_prog.cur_block_cnt);
				_flash_prog.bad_block_cnt++;
				continue;
			}
			else if (ret < 0)
			{
				if (errno == EOPNOTSUPP)
				{
					bbtest = 0;
					if (isNAND)
					{
						g_warning("%s mtd_device [%s] : Bad block check not available", __FUNCTION__, mtd_device);
						_flash_prog.state = NF_UTIL_FLASH_PRGT_ERASE_FAIL;
				
						return FALSE;
					}
				}
				else {
					g_warning("%s mtd_device [%s] : MTD get bad block failed", __FUNCTION__, mtd_device);
					_flash_prog.state = NF_UTIL_FLASH_PRGT_ERASE_FAIL;
					
					return FALSE;
				}
			}
		}

		if (!quiet)
		{
			g_print("\rErasing %d Kibyte @ %x -- %2llu %% complete.",
						meminfo.erasesize / 1024, erase.start,
						(unsigned long long)erase.start * 100 / mtdoffset_end);
		}

		fflush(stdout);

		if (ioctl(fd, MEMERASE, &erase) != 0)
		{
			g_warning("%s mtd_device [%s] : MTD Erase fail", __FUNCTION__, mtd_device);
			continue;
		}
	}

	if(_flash_prog.cur_block_cnt ==_flash_prog.tot_block_cnt)
		_flash_prog.state = NF_UTIL_FLASH_PRGT_ERASE_FINISH;

	if (!quiet)
		g_print("\n");

	//erase finigh... struct init to 0	
	memset(&_flash_prog, 0, sizeof(_flash_prog));

	g_message("%s Erasing Finish", __FUNCTION__);
	
	return TRUE;
}

#if 0
static size_t drop_ffs(struct mtd_info_user *mtd, const u_char *buf,
			const size_t *len)
{
	size_t l = *len;
	ssize_t i;

	for (i = l - 1; i >= 0; i--)
		if (buf[i] != 0xFF)
			break;

	/* The resulting length must be aligned to the minimum flash I/O size */
	l = i + 1;
	l = (l + mtd->writesize - 1) / mtd->writesize;
	l *=  mtd->writesize;

	/*
	 * since the input length may be unaligned, prevent access past the end
	 * of the buffer
	 */
	return min(l, *len);
}

static int check_skip_len(struct mtd_info_user *mtd, loff_t offset, size_t length,
			  size_t *used, int fd)
{
	size_t len_excl_bad = 0;
	int ret = 0;

	while (len_excl_bad < length) {
		size_t block_len, block_off;
		loff_t block_start;

		if (offset >= mtd->size)
			return -1;

		block_start = offset & ~(loff_t)(mtd->erasesize - 1);
		block_off = offset & (mtd->erasesize - 1);
		block_len = mtd->erasesize - block_off;

		#if 0
			if (!nand_block_isbad(mtd, block_start))
				len_excl_bad += block_len;
			else
				ret = 1;
		#else
			if((ret = ioctl(fd, MEMGETBADBLOCK, &offset)) < 0) {
				g_warning("%s MEMGETBADBLOCK Ioctl Error.. ret [%d]", __FUNCTION__, ret);
				_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FAIL;

				return FALSE;
			}

			if(ret == 1) {
				len_excl_bad += block_len;
			}
			else {
				ret = 1;
			}
		#endif

		offset += block_len;
		*used += block_len;
	}

	/* If the length is not a multiple of block_len, adjust. */
	if (len_excl_bad > length)
		*used -= (len_excl_bad - length);

	return ret;
}

gboolean nf_flash_write_trimffs(gint mtd_block_num, gchar *img_path, gboolean autoplace, gboolean writeoob,
						cb_flash_fxn_t cb_func, gpointer context, int flags)
{
	gint fd=0, ifd=0, imglen=0;
	int rval = 0, blocksize;
	#if 0
		size_t left_to_write = *length;
	#else
		size_t left_to_write=0;
	#endif
	size_t used_for_write = 0;
	#if 0
		u_char *p_buffer = buffer;
	#endif
	int readlen=0, cnt=0, ret=0;
	int need_skip;
	gint noecc=0;
	struct mtd_info_user mtd;
	struct mtd_oob_buf oob;
	gchar mtd_device[FLASH_BUF_MAX_LEN] = {0,};
	unsigned char dataBuf[NAND_LARGE_BLOCK_SIZE_PAGE];

	// Add pakkhman
	loff_t offset=0;
	loff_t lim=0;

	memset(_oobbuf, 0xff, sizeof(_oobbuf));
	memset(&_flash_prog, 0, sizeof(_flash_prog));

	sprintf(mtd_device,"/dev/mtd%d", mtd_block_num);
	g_message("%s mtd_device [%s] img_path [%s]", __FUNCTION__, mtd_device, img_path);

	#if 0
		g_message("autoplace [%d]   writeoob[%d]\n", autoplace, writeoob);
		g_message("mtd_device : %s\n", mtd_device);
		g_message("img : %s\n",img);
	#endif

	/* Open the device */
	if ((fd = open(mtd_device, O_RDWR)) == -1) {
		g_warning("%s Flash Device Open Error.. fd [%d] mtd_device [%s]", __FUNCTION__, fd, mtd_device);
		_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FAIL;
		#ifdef DEBUG_NF_FLASH_PROG_CBFUNC
			cb_func(&temp, NULL);
		#endif

		return 0;
	}

	/* Fill in MTD device capability structure */
	if (ioctl(fd, MEMGETINFO, &mtd) != 0) {
		g_warning("%s MEMGETINFO Ioctl Error.. fd[%d]", __FUNCTION__, fd);
		close(fd);
		_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FAIL;
		#ifdef DEBUG_NF_FLASH_PROG_CBFUNC
			cb_func(&temp, NULL);
		#endif

		return 0;
	}

	oob.length = mtd.oobsize;
	oob.ptr = noecc ? _oobreadbuf : _oobbuf;

	/* Open the input file */
	if ((ifd = open(img_path, O_RDONLY)) == -1) {
		g_warning("%s open input file error.. ifd [%d] img_path [%s]", __FUNCTION__, ifd, img_path);
		
		_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FAIL;
		#ifdef DEBUG_NF_FLASH_PROG_CBFUNC
			cb_func(&temp, NULL);
		#endif
		return FALSE;
	}

	// get image length
	imglen = lseek(ifd, 0, SEEK_END);
	lseek (ifd, 0, SEEK_SET);

	// pakkhman fix
	left_to_write=imglen;
	lim=mtd.size;

	#if 0
		if (actual)
			*actual = 0;
	#endif

	blocksize = mtd.erasesize;

	/*
	 * nand_write() handles unaligned, partial page writes.
	 *
	 * We allow length to be unaligned, for convenience in
	 * using the $filesize variable.
	 *
	 * However, starting at an unaligned offset makes the
	 * semantics of bad block skipping ambiguous (really,
	 * you should only start a block skipping access at a
	 * partition boundary).  So don't try to handle that.
	 */
	if ((offset & (mtd.writesize - 1)) != 0) {
		printf("Attempt to write non page-aligned data\n");
		imglen = 0;
		return -EINVAL;
	}

	need_skip = check_skip_len(&mtd, offset, &imglen, &used_for_write, fd);

	#if 0
		if (actual)
			*actual = used_for_write;
	#endif

	if (need_skip < 0) {
		printf("Attempt to write outside the flash area\n");
		imglen = 0;
		return -EINVAL;
	}

		if (used_for_write > lim) {
			puts("Size of write exceeds partition or device limit\n");
		imglen = 0;
		return -EFBIG;
	}

	if (!need_skip && !(flags & WITH_DROP_FFS)) {
		#if 0
			rval = nand_write(mtd, offset, imglen, buffer);

			if ((flags & WITH_WR_VERIFY) && !rval)
				rval = nand_verify(mtd, offset, &imglen, buffer);

			if (rval == 0)
				return 0;
		#endif

		imglen = 0;
		printf("NAND write to offset %llx failed %d\n",
			offset, rval);
		return rval;
	}

	while (left_to_write > 0) {
		size_t block_offset = offset & (mtd.erasesize - 1);
		size_t write_size, truncated_write_size;
		loff_t offset_chk=0;


		#if 0
			if (nand_block_isbad(mtd, offset & ~(mtd.erasesize - 1))) {
				printf("Skip bad block 0x%08llx\n",
					offset & ~(mtd.erasesize - 1));
				offset += mtd.erasesize - block_offset;
				continue;
			}
		#else
			offset_chk=offset & ~(mtd.erasesize - 1);
			if((ret = ioctl(fd, MEMGETBADBLOCK, &offset_chk)) < 0) {
				g_warning("%s MEMGETBADBLOCK Ioctl Error.. ret [%d]", __FUNCTION__, ret);
				printf("Skip bad block 0x%08llx\n",
					offset & ~(mtd.erasesize - 1));
				offset += mtd.erasesize - block_offset;
				continue;
			}
		#endif

		if (left_to_write < (blocksize - block_offset))
			write_size = left_to_write;
		else
			write_size = blocksize - block_offset;

	   	readlen = (int)write_size;
		if ((cnt = read(ifd, dataBuf, (size_t)readlen)) != readlen)
		{
			#if 0
			if (cnt == 0)   // EOF
				break;
			g_warning ("File I/O error on input file");
			goto closeall;
			#endif
		}

		truncated_write_size = write_size;
//#ifdef CONFIG_CMD_NAND_TRIMFFS
#if 0
		if (flags & WITH_DROP_FFS)
			truncated_write_size = drop_ffs(mtd, p_buffer,
					&write_size);
#else
		if (flags & WITH_DROP_FFS)
			truncated_write_size = drop_ffs(&mtd, dataBuf,
					&write_size);
#endif
//#endif

		#if 0
			rval = nand_write(mtd, offset, &truncated_write_size,
					p_buffer);
		#else
			if ((guint)pwrite(fd, dataBuf, mtd.writesize, offset) != mtd.writesize) {
				printf("Data Page Write Error!! offset[0x%08x]\n", offset);
			}
		#endif

#if 0
		if ((flags & WITH_WR_VERIFY) && !rval) {
			#if 0
				rval = nand_verify(mtd, offset,
					truncated_write_size, p_buffer);
			#else
				/* Read Page Data from input file */
				if ((cnt = read(ifd, dataBuf, (size_t)readlen)) != readlen)
				{
					#if 0
					if (cnt == 0)   // EOF
						break;
					g_warning ("File I/O error on input file");
					goto closeall;
					#endif
				}
				if ((guint)pwrite(fd, dataBuf, meminfo.writesize, offset) != meminfo.writesize) {
					printf("Data Page Write Error!! offset[0x%08x]\n", offset);
				}
			#endif
		}
#endif
		offset += write_size;
//		p_buffer += write_size;

		if (rval != 0) {
			printf("NAND write to offset %llx failed %d\n",
				offset, rval);
#if 0
			*length -= left_to_write;
#else
			imglen-=left_to_write;
#endif
			return rval;
		}

		left_to_write -= write_size;
	}

	return TRUE;
}
#endif

/**
	@brief							flash write
	@param[in]	mtd_block_num		mtd block number    
	@param[in]	img_path			image path
	@param[in]	autoplace			1 is autoplace ecc, 0 is not
	@param[in]	writeoob			1 is oob write.. 0 is not...
	@return		gboolean			%TRUE on success, %FALSE if an error occurred
*/
gboolean nf_flash_write(gint mtd_block_num, gchar *img_path, gboolean autoplace, gboolean writeoob,
						cb_flash_fxn_t cb_func, gpointer context)
{
	gint cnt, fd, ifd, imglen=0, pagelen, baderaseblock, blockstart=-1;
	struct mtd_info_user meminfo;
	struct mtd_oob_buf oob;
	loff_t offs;
	gint ret, readlen;
	gint oobinfochanged = 0;
	struct nand_oobinfo old_oobinfo;
	gchar mtd_device[FLASH_BUF_MAX_LEN] = {0,};
	gchar img[FLASH_BUF_MAX_LEN] = {0,};
	guint mtdoffset = 0;
	/* options */
	gint quiet = 0;
	gint markbad = 0;
	gint noecc = 0;
	gint pad = 0;
	gint blockalign = 1; /*default to using 16K block size */
	gint tot_block_cnt = 0;
	gint img_tot_block_cnt = 0;
	NF_UTIL_FLASH_PROGRESS temp;
	gint i=0;

	g_return_val_if_fail(mtd_block_num < MAX_MTD_PARTION_CNT && mtd_block_num >=0, 0);
	g_return_val_if_fail(img_path != NULL,0);

	memset(_oobbuf, 0xff, sizeof(_oobbuf));
	memset(&_flash_prog, 0, sizeof(_flash_prog));

	sprintf(mtd_device,"/dev/mtd%d", mtd_block_num);
	g_message("%s mtd_device [%s] img_path [%s]", __FUNCTION__, mtd_device, img_path);

	#if 0
		g_message("autoplace [%d]   writeoob[%d]\n", autoplace, writeoob);
		g_message("mtd_device : %s\n", mtd_device);
		g_message("img : %s\n",img);
	#endif

	/* Open the device */
	if ((fd = open(mtd_device, O_RDWR)) == -1) {
		g_warning("%s Flash Device Open Error.. fd [%d] mtd_device [%s]", __FUNCTION__, fd, mtd_device);
		_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FAIL;
		#ifdef DEBUG_NF_FLASH_PROG_CBFUNC
			cb_func(&temp, NULL);
		#endif

		return 0;
	}

	/* Fill in MTD device capability structure */
	if (ioctl(fd, MEMGETINFO, &meminfo) != 0) {
		g_warning("%s MEMGETINFO Ioctl Error.. fd[%d]", __FUNCTION__, fd);
		close(fd);
		_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FAIL;

		#ifdef DEBUG_NF_FLASH_PROG_CBFUNC
			cb_func(&temp, NULL);
		#endif
		
		return 0;
	}

	/* Make sure device page sizes are valid */
	if (!(meminfo.oobsize == 64	&& meminfo.writesize == 2048)	&&
		!(meminfo.oobsize == 32	&& meminfo.writesize == 1024)	&&
		!(meminfo.oobsize == 16 && meminfo.writesize == 512 )	&&
		!(meminfo.oobsize == 8 	&& meminfo.writesize == 256 )	&&
		!(meminfo.oobsize == 200&& meminfo.writesize == 4096)) 
	{
		g_warning("%s invalid page size. meminfo.oobsize[%d] meminfo.writesize[%d]",
					__FUNCTION__, meminfo.oobsize, meminfo.writesize);
		close(fd);
		_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FAIL;
#ifdef DEBUG_NF_FLASH_PROG_CBFUNC
		cb_func(&temp, NULL);
#endif
		return 0;
	}

	if (autoplace)
	{
		/* Read the current oob info */
		if (ioctl (fd, MEMGETOOBSEL, &old_oobinfo) != 0) {
			g_warning ("%s MEMGETOOBSEL Ioctl Error.. fd[%d]", __FUNCTION__, fd);
			close (fd);
			_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FAIL;
#ifdef DEBUG_NF_FLASH_PROG_CBFUNC
			cb_func(&temp, NULL);
#endif
			return 0;
		}

		/* autoplace ECC ? */
		if (autoplace && (old_oobinfo.useecc != MTD_NANDECC_AUTOPLACE))
		{
			if (ioctl (fd, MEMSETOOBSEL, &autoplace_oobinfo) != 0) {
				g_warning ("%s MEMSETOOBSEL Ioctl Error.. fd[%d]", __FUNCTION__, fd);
				close (fd);
				_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FAIL;
#ifdef DEBUG_NF_FLASH_PROG_CBFUNC
				cb_func(&temp, NULL);
#endif
				return 0;
			}
			oobinfochanged = 1;
		}
	}

	oob.length = meminfo.oobsize;
	oob.ptr = noecc ? _oobreadbuf : _oobbuf;

	/* Open the input file */
	if ((ifd = open(img_path, O_RDONLY)) == -1) {
		g_warning("%s open input file error.. ifd [%d] img_path [%s]", __FUNCTION__, ifd, img_path);
		
		_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FAIL;
#ifdef DEBUG_NF_FLASH_PROG_CBFUNC
		cb_func(&temp, NULL);
#endif
		goto restoreoob;
	}

	// get image length
	imglen = lseek(ifd, 0, SEEK_END);
	lseek (ifd, 0, SEEK_SET);

	//if writeoob == 1, pagelen is 2112(NAND_LARGE_BLOCK_SIZE_PAGE+NAND_LARGE_BLOCK_SIZE_OOB)
	pagelen = (gint)(meminfo.writesize + ((writeoob == 1) ? meminfo.oobsize : 0));
	
	if(!(imglen %pagelen))
		img_tot_block_cnt = imglen/(gint)meminfo.erasesize;
	else
		img_tot_block_cnt = (imglen/(gint)meminfo.erasesize) + 1;

//	g_print("%s pagelen [%d] imglen [%d]\n", __FUNCTION__, pagelen, imglen);
	// Check, if file is pagealigned
	#if 0
	if ((!pad) && ((imglen % pagelen) != 0)) {
		fprintf (stderr, "Input file is not page aligned\n");
		goto closeall;
	}
	#endif
	
	// Check, if length fits into device
	if( ((guint)(imglen / pagelen) * meminfo.writesize) > (meminfo.size - mtdoffset)) {
		g_warning("%s Image %d bytes, NAND page %d bytes, OOB area %u bytes, device size %u bytes\n",
					__FUNCTION__, imglen, pagelen, meminfo.writesize, meminfo.size);
		g_warning("%s Input file does not fit into device. Input file[%s]", __FUNCTION__, img_path);
		
		_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FAIL;
		goto closeall;
	}

	tot_block_cnt= (gint)(meminfo.size/meminfo.erasesize);
	_flash_prog.tot_block_cnt = (guint)tot_block_cnt;

	g_print("%s img_tot_block_cnt[%d] imglen[%d] tot_block_cnt[%d]\n",
				__FUNCTION__, img_tot_block_cnt, imglen, _flash_prog.tot_block_cnt);
	/* Get data from input and write to the device */
	while (imglen && (mtdoffset < meminfo.size))
	{
		if(mtdoffset ==0)
			_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_BEGIN;
		else if(mtdoffset !=0 && (_flash_prog.cur_block_cnt < (guint)img_tot_block_cnt))
			_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_RUN;

		// new eraseblock , check for bad block(s)
		// Stay in the loop to be sure if the mtdoffset changes because
		// of a bad block, that the next block that will be written to
		// is also checked. Thus avoiding errors if the block(s) after the
		// skipped block(s) is also bad (number of blocks depending on
		// the blockalign
		while (blockstart != (gint)((mtdoffset & (~meminfo.erasesize + 1))))
		{
			blockstart = (gint)(mtdoffset & (~meminfo.erasesize + 1));
			offs = blockstart;
			baderaseblock = 0;
			
			if (!quiet)
			{
				g_message("%s Writing data to block %x", __FUNCTION__, blockstart);
				_flash_prog.cur_block_cnt++;
			}

			/* Check all the blocks in an erase block for bad blocks */
			do {
				if ((ret = ioctl(fd, MEMGETBADBLOCK, &offs)) < 0)
				{
					g_warning("%s MEMGETBADBLOCK Ioctl Error.. ret [%d]", __FUNCTION__, ret);
					_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FAIL;
					goto closeall;
				}
				
				if (ret == 1)
				{
					baderaseblock = 1;
					if (!quiet)
					{
						g_warning("%s Bad block at %x, %u block(s) ""from %x will be skipped _flash_prog.cur_block_cnt [%d]\n",
						__FUNCTION__, (gint)offs, blockalign, blockstart, _flash_prog.cur_block_cnt);
					}
				}
				/* if bad block , block cnt++ */
				if (baderaseblock) {
					mtdoffset = (guint)blockstart + meminfo.erasesize;
					_flash_prog.bad_block_cnt++;
				}
				offs +=  meminfo.erasesize / (guint)blockalign;
			} while ( offs < (guint)blockstart + meminfo.erasesize );
		}
		
	   	readlen = (gint)meminfo.writesize;
		
		if (pad && (imglen < readlen))
		{
			readlen = imglen;
			memset(_writebuf + readlen, 0xff, meminfo.writesize - (guint)readlen);
		}
		
		/* Read Page Data from input file */
		if ((cnt = read(ifd, _writebuf, (size_t)readlen)) != readlen)
		{
			#if 0
			if (cnt == 0)   // EOF
				break;
			g_warning ("File I/O error on input file");
			goto closeall;
			#endif
		}

		if (writeoob)
		{
			/* Read OOB data from input file, exit on failure */
			if ((cnt = read(ifd, _oobreadbuf, meminfo.oobsize)) != (ssize_t)meminfo.oobsize) {
				g_warning(" %s input file read error.. input file [%s]", __FUNCTION__, img_path);
				_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FAIL;
				goto closeall;
			}
			if (!noecc) {
				gint i, start, len;
				/*
				*  We use autoplacement and have the oobinfo with the autoplacement
				* information from the kernel available
				*
				* Modified to support out of order oobfree segments,
				* such as the layout used by diskonchip.c
				*/
				if (!oobinfochanged && (old_oobinfo.useecc == MTD_NANDECC_AUTOPLACE))
				{
					for (i = 0;old_oobinfo.oobfree[i][1]; i++) {
						/* Set the reserved bytes to 0xff */
						start = (gint)old_oobinfo.oobfree[i][0];
						len = (gint)old_oobinfo.oobfree[i][1];
						memcpy(_oobbuf + start, _oobreadbuf + start, (size_t)len);
					}
				}
				else
				{
					/* Set at least the ecc byte positions to 0xff */
					start = (gint)old_oobinfo.eccbytes;
					len = (gint)((gint)meminfo.oobsize - start);
					memcpy(_oobbuf + start, (_oobreadbuf+start), (size_t)len);
				}
			}
			
			/* Write OOB data first, as ecc will be placed in there*/
			oob.start = mtdoffset;

			if (ioctl(fd, MEMWRITEOOB, &oob) != 0) {
				g_warning(" %s MEMWRITEOOB ioctl Error.. fd [%d]", __FUNCTION__, fd);
				_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FAIL;
				goto closeall;
			}
			
			imglen -= (gint)meminfo.oobsize;
		}

		/* Write out the Page data */
		if ((guint)pwrite(fd, _writebuf, meminfo.writesize, (off_t)mtdoffset) != meminfo.writesize)
		{
			gint rewind_blocks;
			off_t rewind_bytes;
			erase_info_t erase;

			g_warning("%s pwrite error mtdoffset [%d]", __FUNCTION__, mtdoffset);
            
			/* Must rewind to blockstart if we can */
            rewind_blocks = (gint)((mtdoffset - (guint)blockstart) / meminfo.writesize); /* Not including the one we just attempted */
			rewind_bytes = (off_t)((rewind_blocks * (gint)meminfo.writesize) + readlen);
			if (writeoob)
				rewind_bytes += (rewind_blocks + 1) * (off_t)meminfo.oobsize;
			if (lseek(ifd, -rewind_bytes, SEEK_CUR) == -1)
			{
				g_warning("%s lseek error ifd [%d]", __FUNCTION__, ifd);
				g_warning("%s Failed to seek backwards to recover from write error", __FUNCTION__);
				_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FAIL;
				goto closeall;
			}
                    
		 	erase.start = (guint)blockstart;
			erase.length = meminfo.erasesize;

			g_warning("%s Erasing failed write from %08x-%08x\n",
					__FUNCTION__, erase.start, erase.start+erase.length-1);

			if(ioctl(fd, MEMERASE, &erase) != 0) {
				g_warning("%s MEMERASE ioctl error.. fd [%d]", __FUNCTION__, fd);
				_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FAIL;
				goto closeall;
			}
			
			if(markbad) {
				loff_t bad_addr = mtdoffset & (~(meminfo.erasesize / (guint)blockalign) + 1);
				g_message("Marking block at %08lx bad", (glong)bad_addr);

				if (ioctl(fd, MEMSETBADBLOCK, &bad_addr)) {
					g_warning("%s MEMSETBADBLOCK ioctl error.. fd [%d] bad_addr [%08lx]", __FUNCTION__, fd, (glong)bad_addr);
					/* But continue anyway */
				}
			}

			mtdoffset = (guint)blockstart + meminfo.erasesize;
			imglen += rewind_blocks * (gint)meminfo.writesize;

			continue;
		}
		
		imglen -= readlen;
		mtdoffset += meminfo.writesize;
	}

	if(writeoob)
	{
		if(_flash_prog.cur_block_cnt == ((guint)img_tot_block_cnt+_flash_prog.bad_block_cnt))
			_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FINISH;
	}
	else
	{
		if(_flash_prog.cur_block_cnt == (guint)tot_block_cnt)
			_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FINISH;
	}

	memset(&_flash_prog, 0, sizeof(_flash_prog));
	
	g_message("%s finish flash write..", __FUNCTION__);

closeall:
	close(ifd);

restoreoob:
	if(oobinfochanged == 1)
	{
		if(ioctl (fd, MEMSETOOBSEL, &old_oobinfo) != 0)
		{
			g_warning("%s MEMSETOOBSEL ioctl error.. fd [%d]", __FUNCTION__, fd);
			close (fd);
			return 0;
		}
	}
	
	close(fd);
#if 0
	if(imglen > 0)
	{
		g_warning("%s Data was only partially written due to image lengh not fit.. remaning image length [%d]", 
					__FUNCTION__, imglen);
		return TRUE;
	}
#endif
	return 1;
}

//#define DEBUG_FLASH_READ
gboolean nf_flash_read(gint mtd_block_num, guint offs, gint read_oob, guchar* dataBuf, guchar* oobBuf)
{
	gulong ofs, end_addr = 0;
	loff_t blockstart = 1;
	gint ret=0, i=0, fd=0, bs=0, badblock = 0;
	struct mtd_oob_buf oob = {0, 16, _oobbuf};
	mtd_info_t meminfo;
	gint oobinfochanged = 0 ;
	struct nand_oobinfo old_oobinfo;
	struct mtd_ecc_stats stat1, stat2;
	gchar mtddev[FLASH_BUF_MAX_LEN] = {0,};
	
	gint eccstats = 0;
	gint noecc =1;						// don't error correct
	gulong	length =0;					// dump length
	gulong	start_addr = offs;				// start address
	
	g_return_val_if_fail(mtd_block_num < MAX_MTD_PARTION_CNT && mtd_block_num >=0, 0);
	g_return_val_if_fail(dataBuf != NULL, 0);

	if(read_oob)
		g_return_val_if_fail(oobBuf != NULL, 0);

	sprintf(mtddev,"/dev/mtd%d", mtd_block_num);

#ifdef DEBUG_FLASH_READ
	g_message("%s mtddev [%s]", __FUNCTION__, mtddev);
#endif

	/* Open MTD device */
	if ((fd = open(mtddev, O_RDONLY)) == -1) {
		g_warning("%s open flash device error fd[%d] mtddev[%s]", __FUNCTION__, fd, mtddev);
		close(fd);
		return FALSE;
	}
	
	/* Fill in MTD device capability structure */
	if (ioctl(fd, MEMGETINFO, &meminfo) != 0) {
		g_warning("%s MEMGETINFO ioctl error.. fd[%d]", __FUNCTION__, fd);
		close(fd);
		return FALSE;
	}
	
	/* Make sure device page sizes are valid */
	if (!(meminfo.oobsize == 64	&& meminfo.writesize == 2048)	&&
		!(meminfo.oobsize == 32	&& meminfo.writesize == 1024)	&&
		!(meminfo.oobsize == 16 && meminfo.writesize == 512 )	&&
		!(meminfo.oobsize == 8 	&& meminfo.writesize == 256 )	&&
		!(meminfo.oobsize == 200&& meminfo.writesize == 4096)) 
	{
		g_warning("%s invalid page size. meminfo.oobsize[%d] meminfo.writesize[%d]",
					__FUNCTION__, meminfo.oobsize, meminfo.writesize);
		close(fd);
		return FALSE;
	}
	
	/* Read the real oob length */
	oob.length = meminfo.oobsize;		//64

	//oobinfochanged == 1
	if (noecc)  {
		ret = ioctl(fd, MTDFILEMODE, (void *) MTD_MODE_RAW);	//ret -1
		if (ret == 0) {
			oobinfochanged = 2;
		} 
		else {
			switch (errno) {
				case ENOTTY:
					if (ioctl (fd, MEMGETOOBSEL, &old_oobinfo) != 0) {
						g_warning ("%s MEMGETOOBSEL ioctl error..", __FUNCTION__);
						close (fd);
						return FALSE;
					}
					if (ioctl (fd, MEMSETOOBSEL, &none_oobinfo) != 0) {
						g_warning ("%s MEMSETOOBSEL ioctl error..",__FUNCTION__);
						close (fd);
						return FALSE;
					}
					oobinfochanged = 1;			//here
					break;
				default:
					g_warning ("%s MTDFILEMODE ioctl error..",__FUNCTION__);
					close (fd);
					return FALSE;
			}
		}
	}
   	else {
		/* check if we can read ecc stats */
		if (!ioctl(fd, ECCGETSTATS, &stat1)) {
			eccstats = 1;
			g_warning("%s ECC failed           [%d]", __FUNCTION__, stat1.failed);
			g_warning("%s ECC corrected        [%d]", __FUNCTION__, stat1.corrected);
			g_warning("%s Number of bad blocks [%d]", __FUNCTION__, stat1.badblocks);
			g_warning("%s Number of bbt blocks [%d]", __FUNCTION__, stat1.bbtblocks);
		} else
			g_warning("%s No ECC status information available", __FUNCTION__);
	}

	/* Initialize start/end addresses and block size */
	if (length)
		end_addr = start_addr + length;
	if (!length || end_addr > meminfo.size)
		end_addr = meminfo.size;
	
	if(offs > end_addr)
	{
		g_warning("%s Offset is Wrong.. Offset[0x%08x]", __FUNCTION__, offs);
		close(fd);
		return FALSE;
	}

	bs = (gint)meminfo.writesize;	//2048

	//check page aligne	
	if(offs % (guint)bs)
	{
		g_warning("%s Not Page Aligne.. Offset[0x%08x]", __FUNCTION__, offs);
		close(fd);
		return FALSE;
	}

#ifdef DEBUG_FLASH_READ
	/* Print informative message */
	g_message("%s Block size %u, page size %u, OOB size %u",
				__FUNCTION__, meminfo.erasesize, meminfo.writesize, meminfo.oobsize);
	g_message("%s Reading data at 0x%08x ...", __FUNCTION__, (guint)offs);
#endif	
	
	for (ofs = start_addr; ofs < end_addr ; ofs+=meminfo.erasesize) {
		//bad block check
		if (blockstart != (ofs & (~meminfo.erasesize + 1))) {
			blockstart = ofs & (~meminfo.erasesize + 1);
			
			if ((badblock = ioctl(fd, MEMGETBADBLOCK, &blockstart)) < 0) {
				g_warning("%s MEMGETBADBLOCK ioctl error badblock [%d]", __FUNCTION__, badblock);
				close(fd);
				return FALSE;
			}
		}
		
		if(!(badblock == 1))
		{
			if(offs >= ofs && offs < ofs+meminfo.erasesize)
				break;
		}
		else	//if bad block .. increase offset 
		{
#ifdef DEBUG_FLASH_READ
			g_warning("%s Bad Block is founded..at 0x%lx  offset will be changed [%x] ==>  [%x]", 
						__FUNCTION__, ofs, offs, offs + meminfo.erasesize);
#endif
			offs += meminfo.erasesize;
		}
	}

	memset(_readbuf, 0x0, sizeof(_readbuf));
	if (pread(fd, _readbuf, (size_t)bs, (off_t)offs) != bs)
	{
		g_warning("%s Nand Flash Page Read Error.. Offset[0x%lx]", __FUNCTION__, ofs);
		return FALSE;
	}
	memcpy(dataBuf, _readbuf, sizeof(_readbuf));

	//read oob data
	if(read_oob)
	{
		oob.start = offs;
		if (ioctl(fd, MEMREADOOB, &oob) != 0)
		{
			g_warning("%s MEMREADOOB ioctl error.. ofs[%ld]", __FUNCTION__, ofs);
			close(fd);
			return FALSE;
		}
	}
	if(read_oob)
		memcpy(oobBuf, _oobbuf, sizeof(_oobbuf)); 
#ifdef DEBUG_FLASH_READ
	for (i = 0; i < bs; i += 16) {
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
	
	if(read_oob)
	{
		for(i=0; i<meminfo.oobsize; i+= 16)
		{
			g_print("  OOB Data: %02x %02x %02x %02x %02x %02x "
						"%02x %02x %02x %02x %02x %02x %02x %02x %02x %02x\n",
						oobBuf[i], oobBuf[i+1], oobBuf[i+2],
						oobBuf[i+3], oobBuf[i+4], oobBuf[i+5],
						oobBuf[i+6], oobBuf[i+7], oobBuf[i+8],
						oobBuf[i+9], oobBuf[i+10], oobBuf[i+11],
						oobBuf[i+12], oobBuf[i+13], oobBuf[i+14],
						oobBuf[i+15]);
		}
	}
#endif
	if (oobinfochanged == 1) {
		if (ioctl (fd, MEMSETOOBSEL, &old_oobinfo) != 0) {
			g_warning ("%s MEMSETOOBSEL ioctl error", __FUNCTION__);
			close(fd);
			return FALSE;
		}
	}
	
	close(fd);
#ifdef DEBUG_FLASH_READ
	g_printf("%s Read Finish!!!\n", __FUNCTION__);
#endif
	return TRUE;
}

//#define DEBUG_FLASH_READ
/** only fw_upgrade **/
gboolean nf_flash_read_block(gint mtd_block_num, guint offs, guchar* dataBuf)
{
	gulong ofs, end_addr = 0;
	loff_t blockstart = 1;
	gint ret=0, i=0, fd=0, bs=0, badblock = 0;
	struct mtd_oob_buf oob = {0, 16, _oobbuf};
	mtd_info_t meminfo;
	gint oobinfochanged = 0 ;
	struct nand_oobinfo old_oobinfo;
	struct mtd_ecc_stats stat1, stat2;
	gchar mtddev[FLASH_BUF_MAX_LEN] = {0,};
	guchar rdBuf[NAND_ERASE_SIZE]={0, };

	gint eccstats = 0;
	gint noecc =1;                      // don't error correct
	gulong  length =0;                  // dump length
	gulong  start_addr = 0;             // start address
	static guint bad_block_cnt[MAX_MTD_PARTION_CNT] = {0,};          

	g_return_val_if_fail(mtd_block_num < MAX_MTD_PARTION_CNT && mtd_block_num >=0, 0);
	g_return_val_if_fail(dataBuf != NULL, 0);

	sprintf(mtddev,"/dev/mtd%d", mtd_block_num);

#ifdef DEBUG_FLASH_READ
	g_message("%s mtddev [%s]", __FUNCTION__, mtddev);
#endif

	/* Open MTD device */
	if ((fd = open(mtddev, O_RDONLY)) == -1) {
		g_warning("%s open flash device error fd[%d] mtddev[%s]", __FUNCTION__, fd, mtddev);
		close(fd);
		return FALSE;
	}

	/* Fill in MTD device capability structure */
	if (ioctl(fd, MEMGETINFO, &meminfo) != 0) {
		g_warning("%s MEMGETINFO ioctl error.. fd[%d]", __FUNCTION__, fd);
		close(fd);
		return FALSE;
	}

	/* Make sure device page sizes are valid */
	if (!(meminfo.oobsize == 64	&& meminfo.writesize == 2048)	&&
		!(meminfo.oobsize == 32	&& meminfo.writesize == 1024)	&&
		!(meminfo.oobsize == 16 && meminfo.writesize == 512 )	&&
		!(meminfo.oobsize == 8 	&& meminfo.writesize == 256 )	&&
		!(meminfo.oobsize == 200&& meminfo.writesize == 4096)) 
	{
		g_warning("%s invalid page size. meminfo.oobsize[%d] meminfo.writesize[%d]",
					__FUNCTION__, meminfo.oobsize, meminfo.writesize);
		close(fd);
		return FALSE;
	}

	/* Read the real oob length */
	oob.length = meminfo.oobsize;       //64

	//oobinfochanged == 1
	if (noecc)  {
		ret = ioctl(fd, MTDFILEMODE, (void *) MTD_MODE_RAW);    //ret -1
		if (ret == 0) {
			oobinfochanged = 2;
		}
		else {
			switch (errno) {
				case ENOTTY:
					if (ioctl (fd, MEMGETOOBSEL, &old_oobinfo) != 0) {
						g_warning ("%s MEMGETOOBSEL ioctl error..", __FUNCTION__);
						close (fd);
						return FALSE;
					}
					if (ioctl (fd, MEMSETOOBSEL, &none_oobinfo) != 0) {
						g_warning ("%s MEMSETOOBSEL ioctl error..",__FUNCTION__);
						close (fd);
						return FALSE;
					}
					oobinfochanged = 1;         //here
					break;
				default:
					g_warning ("%s MTDFILEMODE ioctl error..",__FUNCTION__);
					close (fd);
					return FALSE;
			}
		}
	}
	else {
		/* check if we can read ecc stats */
		if (!ioctl(fd, ECCGETSTATS, &stat1)) {
			eccstats = 1;
			g_warning("%s ECC failed           [%d]", __FUNCTION__, stat1.failed);
			g_warning("%s ECC corrected        [%d]", __FUNCTION__, stat1.corrected);
			g_warning("%s Number of bad blocks [%d]", __FUNCTION__, stat1.badblocks);
			g_warning("%s Number of bbt blocks [%d]", __FUNCTION__, stat1.bbtblocks);
		} else
			g_warning("%s No ECC status information available", __FUNCTION__);
	}

	/* Initialize start/end addresses and block size */
	offs += (bad_block_cnt[mtd_block_num]*meminfo.erasesize);
	start_addr = offs;
	if (length)
		end_addr = start_addr + length;
	if (!length || end_addr > meminfo.size)
		end_addr = meminfo.size;
   
	if(offs > end_addr)
	{
		g_warning("%s Offset is Wrong.. Offset[0x%08x]", __FUNCTION__, offs);
		close(fd);
		return FALSE;
	}

	bs = (gint)meminfo.erasesize;   // 0x20000

	//check block aligne 
	if(offs % (guint)bs)
	{
		g_warning("%s Not Block Aligne.. Offset[0x%08x]", __FUNCTION__, offs);
		close(fd);
		return FALSE;
	}

#ifdef DEBUG_FLASH_READ
	/* Print informative message */
	g_message("%s Block size %u, page size %u, OOB size %u",
				__FUNCTION__, meminfo.erasesize, meminfo.writesize, meminfo.oobsize);
	g_message("%s Reading data at 0x%08x ...", __FUNCTION__, (guint)offs);
#endif
	
	for (ofs = start_addr; ofs < end_addr ; ofs+=meminfo.erasesize) {
		//bad block check
		if (blockstart != (ofs & (~meminfo.erasesize + 1))) {
			blockstart = ofs & (~meminfo.erasesize + 1);

			if ((badblock = ioctl(fd, MEMGETBADBLOCK, &blockstart)) < 0) {
				g_warning("%s MEMGETBADBLOCK ioctl error badblock [%d]", __FUNCTION__, badblock);
				close(fd);
				return FALSE;
			}
		}

		if(!(badblock == 1))
		{
			if(offs >= ofs && offs < ofs+meminfo.erasesize)
				break;
		}
		else    //if bad block .. increase offset 
		{
#ifdef DEBUG_FLASH_READ
			g_warning("%s Bad Block is founded..at 0x%lx  offset will be changed [%x] ==>  [%x]",
						__FUNCTION__, ofs, offs, offs + meminfo.erasesize);
#endif
			bad_block_cnt[mtd_block_num]++;	
			offs += meminfo.erasesize;
		}
	}

	memset(rdBuf, 0x0, sizeof(rdBuf));
	if (pread(fd, rdBuf, (size_t)bs, (off_t)offs) != bs)
	{
		g_warning("%s Nand Flash Page Read Error.. Offset[0x%lx]", __FUNCTION__, ofs);
		return FALSE;
	}
	memcpy(dataBuf, rdBuf, sizeof(rdBuf));

	if (oobinfochanged == 1) {
		if (ioctl (fd, MEMSETOOBSEL, &old_oobinfo) != 0) {
			g_warning ("%s MEMSETOOBSEL ioctl error", __FUNCTION__);
			close(fd);
			return FALSE;
		}
	}
   
	close(fd);
#ifdef DEBUG_FLASH_READ
	g_printf("%s Read Finish!!!\n", __FUNCTION__);
#endif
	return TRUE;
}

/**
	@brief							page write in nand flash
	@param[in]	mtd_block_num		mtd block number
	@param[in]	dataBuf				page data buffer
	@param[in]	oobBuf				oob data buffer
	@param[in]	autoplace			1 is autoplace ecc, 0 is not
	@param[in]	writeoob			1 is oob write.. 0 is not...
	@return		gboolean			%TRUE on success, %FALSE if an error occurred
*/
gboolean nf_flash_page_write(gint mtd_block_num, guint offs, guchar *dataBuf, guchar *oobBuf, gboolean autoplace, 
								gboolean writeoob)
{
	gint fd, baderaseblock;
	loff_t blockstart = -1;
	gulong end_addr=0, start_addr = 0, ofs=0;
	gint badblock = 0;
	struct mtd_info_user meminfo;
	struct mtd_oob_buf oob;
	gint ret, readlen;
	gint oobinfochanged = 0;
	struct nand_oobinfo old_oobinfo;
	gchar mtd_device[FLASH_BUF_MAX_LEN] = {0,};
	gchar img[FLASH_BUF_MAX_LEN] = {0,};
	
	gint noecc = 0;

	g_return_val_if_fail(mtd_block_num < MAX_MTD_PARTION_CNT && mtd_block_num >=0, 0);

	memset(_oobbuf, 0xff, sizeof(_oobbuf));
	memset(&_flash_prog, 0, sizeof(_flash_prog));

	sprintf(mtd_device,"/dev/mtd%d", mtd_block_num);
	g_return_val_if_fail(dataBuf != NULL, 0);
	
	if(writeoob)
		g_return_val_if_fail(oobBuf != NULL, 0);

	#if 0
		g_message("autoplace [%d]   writeoob[%d]\n", autoplace, writeoob);
		g_message("mtd_device : %s\n", mtd_device);
	#endif

	/* Open the device */
	if ((fd = open(mtd_device, O_RDWR)) == -1) {
		g_warning("%s open flash error.. fd [%d] mtd_device [%s]", __FUNCTION__, fd, mtd_device);
		return FALSE;
	}

	/* Fill in MTD device capability structure */
	if (ioctl(fd, MEMGETINFO, &meminfo) != 0) {
		g_warning("%s MEMGETINFO ioctl error.. fd[%d]", __FUNCTION__, fd);
		close(fd);
		return FALSE;
	}


	/* Make sure device page sizes are valid */
	if (!(meminfo.oobsize == 64	&& meminfo.writesize == 2048)	&&
		!(meminfo.oobsize == 32	&& meminfo.writesize == 1024)	&&
		!(meminfo.oobsize == 16 && meminfo.writesize == 512 )	&&
		!(meminfo.oobsize == 8 	&& meminfo.writesize == 256 )	&&
		!(meminfo.oobsize == 200&& meminfo.writesize == 4096)) 
	{
		g_warning("%s invalid page size. meminfo.oobsize[%d] meminfo.writesize[%d]",
					__FUNCTION__, meminfo.oobsize, meminfo.writesize);
		close(fd);
		return FALSE;
	}

	if (autoplace)
	{
		/* Read the current oob info */
		if (ioctl (fd, MEMGETOOBSEL, &old_oobinfo) != 0) {
			g_warning ("%s MEMGETOOBSEL ioctl error.. fd[%d]", __FUNCTION__, fd);
			close (fd);
			return FALSE;
		}

		/* autoplace ECC ? */
		if (autoplace && (old_oobinfo.useecc != MTD_NANDECC_AUTOPLACE))
		{
			if (ioctl (fd, MEMSETOOBSEL, &autoplace_oobinfo) != 0) {
				g_warning ("%s MEMSETOOBSEL ioctl error.. fd[%d]", __FUNCTION__, fd);
				close (fd);
				return FALSE;
			}
			oobinfochanged = 1;
		}
	}
	oob.length = meminfo.oobsize;
	oob.ptr = noecc ? oobBuf : _oobbuf;

	end_addr = meminfo.size;

	if(offs > end_addr)
	{
		g_warning("%s offset is too long.. Offset[0x%08x]", __FUNCTION__, offs);
		return FALSE;
	}

	printf("start_addr [0x%08lx] end_addr [0x%08lx]\n", start_addr, end_addr);

	for (ofs = start_addr; ofs < end_addr ; ofs+=meminfo.erasesize) {
		/* bad block check */
		if (blockstart != (ofs & (~meminfo.erasesize + 1))) {
			blockstart = ofs & (~meminfo.erasesize + 1);

			if ((badblock = ioctl(fd, MEMGETBADBLOCK, &blockstart)) < 0) {
				g_warning("%s MEMGETBADBLOCK Ioctl Error badblock.. Ret[%d]", __FUNCTION__, badblock);
				close(fd);
				return FALSE;
			}
		}

		if(!(badblock == 1))
		{
			if(offs >= ofs && offs < ofs+meminfo.erasesize)
				break;
		}
		else    //if bad block .. increase offset as erase size (0x200000) 
		{
			g_warning("%s Bad Block is founded..at 0x%lx  offset will be changed [%x] ==>  [%x]",
						__FUNCTION__, ofs, offs, offs + meminfo.erasesize);
						offs += meminfo.erasesize;
		}
	}
	
	if(writeoob)
	{
		if (!noecc) {
			gint i=0;
			guint start=0, len=0;

			/*
			*  We use autoplacement and have the oobinfo with the autoplacement
			* information from the kernel available
			*
			* Modified to support out of order oobfree segments,
			* such as the layout used by diskonchip.c
			*/
			if (!oobinfochanged && (old_oobinfo.useecc == MTD_NANDECC_AUTOPLACE))
			{
				for (i = 0;old_oobinfo.oobfree[i][1]; i++) {
					/* Set the reserved bytes to 0xff */
					start = old_oobinfo.oobfree[i][0];
					len = old_oobinfo.oobfree[i][1];
					memcpy(_oobbuf + start, oobBuf + start, (size_t)len);
				}
			}
			else
			{
				/* Set at least the ecc byte positions to 0xff */
				start = old_oobinfo.eccbytes;
				len = meminfo.oobsize - start;
				memcpy(_oobbuf + start, oobBuf + start, (size_t)len);
			}
		}
			
		/* Write OOB data first, as ecc will be placed in there*/
		oob.start = offs;
		if (ioctl(fd, MEMWRITEOOB, &oob) != 0) {
			g_warning(" %s MEMWRITEOOB Ioctl Error.. fd[%d]", __FUNCTION__, fd);
			close (fd);
			return FALSE;
		}
	}
	
	if (pwrite(fd, dataBuf, meminfo.writesize, (off_t)offs) != (ssize_t)meminfo.writesize)
	{
		g_warning("%s pwrite error offset [0x%08x]", __FUNCTION__, offs);
		close (fd);
		return FALSE;
	}

	g_message("%s Finish Flash Write..", __FUNCTION__);

	if(oobinfochanged == 1)
	{
		if(ioctl (fd, MEMSETOOBSEL, &old_oobinfo) != 0)
		{
			g_warning("%s MEMSETOOBSEL ioctl error.. fd [%d]", __FUNCTION__, fd);
			close (fd);
			return FALSE;
		}
	}
	
	close(fd);

	return TRUE;
}

/**
	@brief							flash write for firmware upgrade
	@param[in]	mtd_block_num		mtd block number    
	@param[in]	fp					image data's file pointer
	@param[in]	data_len			image file data length to write
	@param[in]	autoplace			1 is autoplace ecc, 0 is not
	@param[in]	writeoob			1 is oob write.. 0 is not...
	@param[in]	cb_func				call back function
	@param[in]	context				string..
	@return		gboolean			%TRUE on success, %FALSE if an error occurred
*/
gboolean nf_flash_fw_write(gint mtd_block_num, FILE* fp, glong data_len, gboolean autoplace,
							gboolean writeoob, cb_flash_fxn_t cb_func, gpointer context)
{
	gint fd, pagelen, baderaseblock, blockstart = -1;
	glong imglen=0, cur_offset=0, end_addr=0;
	struct mtd_info_user meminfo;
	struct mtd_oob_buf oob;
	loff_t offs;
	gint ret=0, img_block_size=0;
	gint oobinfochanged = 0;
	struct nand_oobinfo old_oobinfo;
	gchar mtd_device[FLASH_BUF_MAX_LEN] = {0,};
	guint mtdoffset=0, readlen=0;
	//options
	gint quiet = 0;
	gint markbad = 0;
	gint noecc = 0;
	gint pad = 0;
	gint blockalign = 1; 				/* default to using 16K block size */
	gint tot_block_cnt = 0;
	gint img_tot_block_cnt = 0;
	gboolean state =FALSE;
	gboolean cb_func_is_null=FALSE;

	#if 0
		int test_cnt=0;
	#endif

	NF_UTIL_FLASH_PROGRESS temp;		/* for progress */

	if(cb_func == NULL) {
		cb_func_is_null = TRUE;
	}
	else {
		cb_func_is_null = FALSE;
	}

	#if 0
		if(mtd_block_num == FW_UPGRADE_RAMDISK_NUM)
		{
			mtd_block_num = FW_UPGRADE_FILESYS_PING_MTD_NUM;
			mtdoffset = FW_UPGRADE_BACKUP_PARTITION_RAM_ADDR;
		}

		if(mtd_block_num == FW_UPGRADE_BACKUP_NUM)
		{
			mtd_block_num = FW_UPGRADE_FILESYS_PING_MTD_NUM;
			mtdoffset = FW_UPGRADE_BACKUP_PARTITION_DATA_ADDR;
		}
	#endif

	g_return_val_if_fail(mtd_block_num < MAX_MTD_PARTION_CNT && mtd_block_num >=0, 0);

	memset(_oobbuf, 0xff, sizeof(_oobbuf));
	memset(&_flash_prog, 0, sizeof(_flash_prog));

	sprintf(mtd_device,"/dev/mtd%d", mtd_block_num);
	g_message("%s mtd_device [%s] data_len[%ld]", __FUNCTION__, mtd_device, data_len);
	g_message("autoplace [%d]   writeoob[%d]\n", autoplace, writeoob);
	g_message("mtd_device : %s\n", mtd_device);

	/* Open the device */
	if ((fd = open(mtd_device, O_RDWR)) == -1) {
		g_warning("%s open flash error.. fd [%d] mtd_device [%s]", __FUNCTION__, fd, mtd_device);
		_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FAIL;

			if(cb_func_is_null != TRUE)
			cb_func(&temp, NULL);

		return 0;
	}

	/* Fill in MTD device capability structure */
	if (ioctl(fd, MEMGETINFO, &meminfo) != 0) {
		g_warning("%s MEMGETINFO ioctl error.. fd[%d]", __FUNCTION__, fd);
		close(fd);
		_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FAIL;
		
		return 0;
	}

	/* Make sure device page sizes are valid */
	if (!(meminfo.oobsize == 64	&& meminfo.writesize == 2048)	&&
		!(meminfo.oobsize == 32	&& meminfo.writesize == 1024)	&&
		!(meminfo.oobsize == 16 && meminfo.writesize == 512 )	&&
		!(meminfo.oobsize == 8 	&& meminfo.writesize == 256 )	&&
		!(meminfo.oobsize == 200&& meminfo.writesize == 4096)) 
	{
		g_warning("%s invalid page size. meminfo.oobsize[%d] meminfo.writesize[%d]",
					__FUNCTION__, meminfo.oobsize, meminfo.writesize);
		close(fd);
		_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FAIL;
		
		return 0;
	}

	if (autoplace)
	{
		/* Read the current oob info */
		if (ioctl (fd, MEMGETOOBSEL, &old_oobinfo) != 0) {
			g_warning ("%s MEMGETOOBSEL ioctl error.. fd[%d]", __FUNCTION__, fd);
			close (fd);
			_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FAIL;
			
			return 0;
		}

		// autoplace ECC ?
		if (autoplace && (old_oobinfo.useecc != MTD_NANDECC_AUTOPLACE))
		{
			if (ioctl (fd, MEMSETOOBSEL, &autoplace_oobinfo) != 0) {
				g_warning ("%s MEMSETOOBSEL ioctl error.. fd[%d]", __FUNCTION__, fd);
				close (fd);
				_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FAIL;
				
				return 0;
			}
			oobinfochanged = 1;
		}
	}

	oob.length = meminfo.oobsize;
	oob.ptr = noecc ? _oobreadbuf : _oobbuf;
	
	imglen = data_len;
	end_addr = (glong)meminfo.size;
	//if writeoob == 1, pagelen is 2112(NAND_LARGE_BLOCK_SIZE_PAGE+NAND_LARGE_BLOCK_SIZE_OOB)
	pagelen = (gint)(meminfo.writesize + ((writeoob == 1) ? meminfo.oobsize : 0));
	
	if(writeoob)		/* 1block's size is erasesize+(64* oobsize) */
	{
		img_block_size = (gint)(meminfo.erasesize + (meminfo.oobsize*(meminfo.erasesize/meminfo.writesize)));
		
		if(!(imglen % img_block_size))
			img_tot_block_cnt = imglen/img_block_size;
		else
			img_tot_block_cnt = (imglen/img_block_size) + 1;
	}
	else
	{
		img_block_size = (gint)meminfo.erasesize;
	
		if(!(imglen % img_block_size))
			img_tot_block_cnt = imglen/img_block_size;
		else
			img_tot_block_cnt = (imglen/img_block_size) + 1;
	}
	
	/* Check, if length fits into device */
	if( ((imglen / (glong)pagelen) * (glong)meminfo.writesize) > (glong)(meminfo.size - mtdoffset)) {
		g_warning("%s Image %ld bytes, NAND page %d bytes, OOB area %u bytes, device size %u bytes\n",
					__FUNCTION__, imglen, pagelen, meminfo.writesize, meminfo.size);
		g_warning("%s Input file does not fit into device", __FUNCTION__);
		
		_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FAIL;
		
		close(fd);
		return FALSE;
	}

	tot_block_cnt= (gint)(meminfo.size/meminfo.erasesize);
	_flash_prog.tot_block_cnt = (guint)img_tot_block_cnt;

	g_print("%s img_tot_block_cnt [%d] imglen [%d] tot_block_cnt [%d]\n",
				__FUNCTION__, img_tot_block_cnt, imglen, _flash_prog.tot_block_cnt);
	cur_offset=ftell(fp);

	g_message("image len[%d] cur_offset [%d]", imglen, cur_offset);
	g_message("end address [%x]", end_addr);

	/* Get data from input and write to the device */
	while (imglen && (mtdoffset < meminfo.size))
	{
		if(mtdoffset == 0)
			_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_BEGIN;
		else if(mtdoffset !=0 && (_flash_prog.cur_block_cnt < (guint)img_tot_block_cnt))
			_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_RUN;

		// new eraseblock , check for bad block(s)
		// Stay in the loop to be sure if the mtdoffset changes because
		// of a bad block, that the next block that will be written to
		// is also checked. Thus avoiding errors if the block(s) after the
		// skipped block(s) is also bad (number of blocks depending on
		// the blockalign
		while ((guint)blockstart != (mtdoffset & (~meminfo.erasesize + 1)))
		{
			blockstart = (gint)(mtdoffset & (~meminfo.erasesize + 1));
			offs = blockstart;
			baderaseblock = 0;
			
			if (!quiet)
				g_message("%s Writing data to block %x", __FUNCTION__, blockstart);

			/* Check all the blocks in an erase block for bad blocks */
			do {
				if ((ret = ioctl(fd, MEMGETBADBLOCK, &offs)) < 0)
				{
					g_warning("%s MEMGETBADBLOCK ioctl error.. ret [%d]", __FUNCTION__, ret);
					_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FAIL;
					close(fd);
					return FALSE;
				}

				if (ret == 1)
				{
					baderaseblock = 1;
					if (!quiet)
					{
						g_warning("%s Bad block at %x, %u block(s) ""from %x will be skipped _flash_prog.cur_block_cnt [%d]\n",
						__FUNCTION__, (gint)offs, blockalign, blockstart, _flash_prog.cur_block_cnt);
					}
				}

				/* if bad block , block cnt++ */
				if (baderaseblock) {
					mtdoffset = (guint)blockstart + meminfo.erasesize;
					_flash_prog.bad_block_cnt++;
				}
				_flash_prog.cur_block_cnt++;
				offs +=  meminfo.erasesize / (guint)blockalign;
			} while ( offs < (guint)blockstart + meminfo.erasesize );
			
			if(cb_func_is_null != TRUE)	
				cb_func(&temp, NULL);
		}
		
	   	readlen = meminfo.writesize;
		
		if (pad && ((guint)imglen < readlen))
		{
			readlen = (guint)imglen;
			memset(_writebuf + readlen, 0xff, (size_t)(meminfo.writesize - readlen));
		}
		
		/* Read Page Data from fp */
		if(readlen > (guint)imglen)
		{
			memset(_writebuf, 0xff, sizeof(_writebuf));
			g_message("%s Page not aligned.. Remaning Len[%ld]", __FUNCTION__, imglen);
			if (fread(_writebuf, (size_t)imglen, 1, fp) != 1)
			{
				g_warning ("%s Reamaining Length fread() Error!!! Remaining Len[%ld]", __FUNCTION__, imglen);
				close(fd);
				return FALSE;
			}
			
			state = TRUE;
		}
		else
		{
			if (fread(_writebuf, (size_t)readlen, 1, fp) != 1)
			{
				gulong offset=(gulong)ftell(fp);
				g_warning ("%s File Read Error!!! Remaining Len[%ld] FP offset[%lx]", __FUNCTION__, imglen, offset);
				close(fd);
				return FALSE;
			}

			#if 0
				if((mtd_block_num == 8) || (mtd_block_num == 9)) {
					int i=0;
					if(test_cnt == 0) {
						for (i = 0; i < readlen; i += 16) {
							g_print("0x%08x: %02x %02x %02x %02x %02x %02x %02x "
									"%02x %02x %02x %02x %02x %02x %02x %02x %02x\n",
									(guint) (offs + i),  _writebuf[i],
									_writebuf[i+1], _writebuf[i+2],
									_writebuf[i+3], _writebuf[i+4],
									_writebuf[i+5], _writebuf[i+6],
									_writebuf[i+7], _writebuf[i+8],
									_writebuf[i+9], _writebuf[i+10],
									_writebuf[i+11], _writebuf[i+12],
									_writebuf[i+13], _writebuf[i+14],
									_writebuf[i+15]);
								
						}
					}
					test_cnt++;
				}
			#endif
		}
		
		if (writeoob)
		{
			/* Read OOB data from input file, exit on failure */
			if((fread(_oobreadbuf, meminfo.oobsize, 1, fp)) != 1)
			{
				g_warning("%s File OOB Read Error!!!", __FUNCTION__);
				_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FAIL;
				close(fd);
				return FALSE;
			}

			if (!noecc) {
				gint i=0;
				guint start=0, len=0;
				/*
				*  We use autoplacement and have the oobinfo with the autoplacement
				* information from the kernel available
				*
				* Modified to support out of order oobfree segments,
				* such as the layout used by diskonchip.c
				*/
				if (!oobinfochanged && (old_oobinfo.useecc == MTD_NANDECC_AUTOPLACE))
				{
					for (i = 0;old_oobinfo.oobfree[i][1]; i++) {
						/* Set the reserved bytes to 0xff */
						start = old_oobinfo.oobfree[i][0];
						len = old_oobinfo.oobfree[i][1];
						memcpy(_oobbuf + start, _oobreadbuf + start, len);
					}
				}
				else
				{
					/* Set at least the ecc byte positions to 0xff */
					start = old_oobinfo.eccbytes;
					len = meminfo.oobsize - start;
					memcpy(_oobbuf + start, _oobreadbuf + start, len);
				}
			}

			/* Write OOB data first, as ecc will be placed in there*/
			oob.start = mtdoffset;

			if (ioctl(fd, MEMWRITEOOB, &oob) != 0) {
				g_warning("%s MEMWRITEOOB ioctl error.. fd [%d]", __FUNCTION__, fd);
				_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FAIL;
				close(fd);
				return FALSE;
			}

			imglen -= (glong)meminfo.oobsize;
		}

		/* Write out the Page data */
		if ((guint)pwrite(fd, _writebuf, meminfo.writesize, (off_t)mtdoffset) != meminfo.writesize)
		{
			g_warning("%s Page Data Write Error!!! fd[%d] Current Offset [0x%08x] Remain Len[0x%08lx]",
								__FUNCTION__, fd, mtdoffset, imglen);
			close(fd);
			return FALSE;
		}

		if(state == TRUE)
		{
			g_message("%s Remaning Len wrote..", __FUNCTION__);
			break;
		}

		imglen -= (glong)readlen;
		mtdoffset += meminfo.writesize;
	}

	if(writeoob)
	{
		if(_flash_prog.cur_block_cnt == (guint)img_tot_block_cnt+_flash_prog.bad_block_cnt)
			_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FINISH;
	}
	else
	{
		if(_flash_prog.cur_block_cnt == (guint)tot_block_cnt)
			_flash_prog.state = NF_UTIL_FLASH_PRGT_WRITE_FINISH;
	}

	memset(&_flash_prog, 0, sizeof(_flash_prog));
	
	if(oobinfochanged == 1)
	{
		if(ioctl (fd, MEMSETOOBSEL, &old_oobinfo) != 0)
		{
			g_warning("%s MEMSETOOBSEL Ioctl error.. fd [%d]", __FUNCTION__, fd);
			close (fd);
			return FALSE;
		}
	}

	g_message("%s Finish Flash Write..", __FUNCTION__);
	
	close(fd);

	return TRUE;
}
