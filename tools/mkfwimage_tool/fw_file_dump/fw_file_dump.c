#include <stdio.h>
#include <time.h>
#include <string.h>
#include <dirent.h>     //for opendir
#include <unistd.h>     //for lseek
#include <sys/stat.h>

#include "fw_file_dump.h"

#define IMG_HEADER_SIZE     sizeof(image_header_t)
#define IMG_LIST_SIZE       sizeof(NF_FW_IMAGE_LIST)

int main(int argc, char **argv)
{
	int i=0;
	
	fw_dump_fw_file_read(argv[1]);

	return 0;
}

gboolean fw_dump_fw_file_read(gchar* filename)
{
    FILE *fp=NULL, *fp_header=NULL;
    image_header_t imgh;
	NF_FW_IMAGE_LIST fwimglist;
	int sect_cnt=0, i=0;
	NF_FW_IMAGE_LIST_TABLE tail_info[IMAGE_TABLE_MAX_NUM];	
	struct stat f_stat;

	memset(&fwimglist, 0x0, IMG_LIST_SIZE);
	memset(&imgh, 0x0, IMG_HEADER_SIZE);
	
	/** File Open **/
	if((fp=fopen(filename, "r")) == NULL)
	{
	    g_warning("%s File Open Error!!! Image Name [%s]",filename);
    	return FALSE;
	}
	
	/** Get FW Image Header Infomation **/
	if(fread(&fwimglist, IMG_LIST_SIZE, 1, fp) != 1)
    {
        g_warning("fread() error!!!");
        fclose(fp);
        return FALSE;
    }

	if((fp_header=fopen("./fw_header.img", "w")) == NULL)
	{
		g_warning("File Write Open Error!! Header Information!!");
        return FALSE;
	}
	else
	{
		g_message("%s line%d Heade Write!!", __FUNCTION__, __LINE__);
		fwimglist.fwheader.seq=0xffffffff;
		fwrite(&fwimglist, 1, IMG_LIST_SIZE, fp_header);
		fclose(fp_header);
	}

	/** FW Image Header Dump **/
	fw_dump_firmwareheader_print(&fwimglist);
	
	/** FW Sector Image Dump **/
	sect_cnt = fwimglist.fwheader.sec_cnt;
	for(i=0; i<sect_cnt; i++)
		fw_dump_imgh_print(&fwimglist.fwheader.sec_header[i]);
	
	/** Get Tail Infomation **/
	if(stat(filename, &f_stat) == -1)
	{
	    g_warning("%s Get File Infomation Error!!! Image Name [%s]",filename);
		return FALSE;
	}

	fseek(fp, 0, SEEK_SET);				// return to 0 file pointer
	fseek(fp, f_stat.st_size - (sizeof(NF_FW_IMAGE_LIST_TABLE) *IMAGE_TABLE_MAX_NUM), SEEK_CUR);
	
	if(fread(&tail_info, (sizeof(NF_FW_IMAGE_LIST_TABLE) *IMAGE_TABLE_MAX_NUM), 1, fp) != 1)      //read tail size
	{
		g_warning("%s tail fread() error!!! ", __FUNCTION__);
		fclose(fp);
		return FALSE;
	}

	if((fp_header=fopen("./fw_tail.img", "w")) == NULL)
	{
		g_warning("File Write Open Error!! Tail Information!!");
        return FALSE;
	}
	else
	{
		g_message("%s line%d Tail Write!!", __FUNCTION__, __LINE__);
		fwrite(&tail_info, 1, (sizeof(NF_FW_IMAGE_LIST_TABLE) *IMAGE_TABLE_MAX_NUM), fp_header);
		fclose(fp_header);
	}


	fw_dump_tail_info(tail_info, sect_cnt);

	g_print("\n==============================> F/W Dump Finish <==============================\n");

	/** Close File Discriptor **/	
	fclose(fp);

	//////////////////// Header / Tail Info Verify!!
	if((fp=fopen("./fw_header.img", "r")) == NULL)
	{
		g_warning("File Read Open Error!! Header Information!!");
        return FALSE;
	}

	if(fread(&fwimglist, IMG_LIST_SIZE, 1, fp) != 1)
    {
        g_warning("fread() error!!!");
        fclose(fp);
        return FALSE;
    }

	fw_dump_firmwareheader_print(&fwimglist);
	
	//////////////////// Tail / Tail Info Verify!!
	if((fp=fopen("./fw_tail.img", "r")) == NULL)
	{
		g_warning("File Read Open Error!! Tail Information!!");
        return FALSE;
	}

	if(fread(&tail_info, (sizeof(NF_FW_IMAGE_LIST_TABLE) *IMAGE_TABLE_MAX_NUM), 1, fp) != 1)
    {
        g_warning("fread() error!!!");
        fclose(fp);
        return FALSE;
    }

	fw_dump_tail_info(tail_info, sect_cnt);

	return TRUE;
}

void fw_dump_firmwareheader_print(NF_FW_IMAGE_LIST *imglist)
{
	g_print("filename   [%s]\n", imglist->filename);
	g_print("magic      [%s]\n", imglist->fwheader.magic);
	g_print("model      [%s]\n", imglist->fwheader.model);
	g_print("vendor     [%s]\n", imglist->fwheader.vendor);
	g_print("lang       [%s]\n", imglist->fwheader.lang);
	g_print("option     [%s]\n", imglist->fwheader.option);
	g_print("version    [%s]\n", imglist->fwheader.version);
	g_print("seq num    [%d]\n", imglist->fwheader.seq);
	g_print("sect_cnt   [%d]\n", imglist->fwheader.sec_cnt);

}

void fw_dump_imgh_print(image_header_t *img_header)
{
	char buf[1024]={0,};
	time_t timestamp;
	timestamp =  (time_t)fw_ntohl(img_header->ih_time);
	
	g_print("==================================================================\n");
	g_print("ih_magic [%08x]\n", img_header->ih_magic);              /* Image Header Magic Number    */
	g_print("ih_hcrc  [%08x]\n", img_header->ih_hcrc);               /* Image Header CRC Checksum    */
	g_print("ih_time  [%08x]\n", img_header->ih_time);               /* Image Creation Timestamp     */
	g_print("ih_size  [%d]\n", fw_ntohl(img_header->ih_size));       /* Image Data Size              */
	g_print("ih_load  [%08x]\n", fw_ntohl(img_header->ih_load));     /* Data  Load  Address          */
	g_print("ih_ep    [%08x]\n", fw_ntohl(img_header->ih_ep));       /* Entry Point Address      */
	g_print("ih_dcrc  [%08x]\n", img_header->ih_dcrc);               /* Image Data CRC Checksum      */
	g_print("ih_os    [%x]\n", img_header->ih_os);                   /* Operating System             */
	g_print("ih_arch  [%x]\n", img_header->ih_arch);                 /* CPU architecture             */
	g_print("ih_type  [%x]\n", img_header->ih_type);                 /* Image Type                   */
	g_print("ih_comp  [%x]\n", img_header->ih_comp);                 /* Compression Type             */
	g_print("ih_name  [%s]\n", img_header->ih_name);                 /* Image Name                   */
	g_print("** Created  %s\n", ctime((&timestamp)));           /* Image Creation Timestamp     */
}

void fw_dump_tail_info(NF_FW_IMAGE_LIST_TABLE *tail_info, gint sect_cnt)
{
	gint i=0;
	
	g_print("=============> Print Tail Infomation <=============\n");
	for(i=0; i<sect_cnt; i++)
	{
		g_print("============> Sector [%d] <============\n", i);
		g_print("Filename         [%s]\n", tail_info[i].name);
		g_print("Ping MTD Num     [%d]\n", tail_info[i].ping_mtd_num);
		g_print("Pong MTD Num     [%d]\n", tail_info[i].pong_mtd_num);
		g_print("crc_check_len    [0x%08x]\n", tail_info[i].crc_check_len);
		g_print("checksum         [0x%08x]\n", tail_info[i].checksum);
		g_print("autoplace        [%d]\n", tail_info[i].autoplace);
		g_print("writeoob         [%d]\n", tail_info[i].writeoob);
		g_print("img_type         [%d]\n", tail_info[i].img_type);
		g_print("is_header_write  [%d]\n", tail_info[i].is_header_write);
		g_print("rsvd1            [%d]\n", tail_info[i].rsvd1);
		g_print("rsvd2            [%d]\n", tail_info[i].rsvd2);

	}
}

