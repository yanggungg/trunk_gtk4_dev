/*
mkfwimage        -u ubootimg -d dspimg -k kernelimg -f filesysimg -l logout
                                --model=          \
                                --vender=         \
                                --lang=            \
                                --option=         \
                                --version=         \
                                --outfilename=   
                                
파일구조 

[NF_FW_IMAGE_HEADER] [ubootimg] [dspimg] ......... [ITXE]
   magic == ITXS
*/
#include <glib.h>

typedef unsigned int __u32;

#define SWAP_LONG(x) \
				((__u32)( \
				(((__u32)(x) & (__u32)0x000000ffUL) << 24) | \
				(((__u32)(x) & (__u32)0x0000ff00UL) <<  8) | \
				(((__u32)(x) & (__u32)0x00ff0000UL) >>  8) | \
				(((__u32)(x) & (__u32)0xff000000UL) >> 24) ))

#define	fw_ntohl(a)		SWAP_LONG(a)
#define	fw_htonl(a)		SWAP_LONG(a)


#define FW_MAX_IMAGE_NAME_LEN		256
#define FILE_READ_LEN				128000

#define FW_MAGIC_S					"ITXS"
#define FW_MAGIC_E					"ITXE"

// for nt9833x
#define FW_PING_LOADER_MTD_NUM		0
#define FW_PING_FDT_MTD_NUM			1
#define FW_PING_ATF_MTD_NUM			3
#define FW_PING_UBOOT_MTD_NUM		4
#define FW_PING_KERNEL_MTD_NUM		6
#define FW_PING_FILESYS_MTD_NUM		7
#define FW_PING_RAMDISK_MTD_NUM		8
#define FW_PING_LOGO_MTD_NUM		9
#define FW_PING_MICOM_MTD_NUM		15		// reserved0

#define FW_PONG_LOADER_MTD_NUM		18
#define FW_PONG_FDT_MTD_NUM			19
#define FW_PONG_ATF_MTD_NUM			21
#define FW_PONG_UBOOT_MTD_NUM		22
#define FW_PONG_KERNEL_MTD_NUM		24
#define FW_PONG_FILESYS_MTD_NUM		25
#define FW_PONG_RAMDISK_MTD_NUM		26
#define FW_PONG_LOGO_MTD_NUM		27
#define FW_PONG_MICOM_MTD_NUM		33

typedef enum _NF_FW_TYPE_E
{
	FW_UBOOT_WRITE		= 0,
	FW_KERNEL_WRITE		= 1,
	FW_FILESYS_WRITE	= 2,
	FW_FDT_WRITE		= 3,
	FW_LOGO_WRITE		= 4,
	FW_ATF_WRITE		= 5,
	FW_LOADER_WRITE		= 6,
	FW_MICOM_WRITE		= 7,
	FW_RAMDISK_WRITE	= 8

} NF_FW_TYPE_E;

#define IH_NMLEN        	32  /* Image Name Length */
#define IH_MAGIC			0x27051900
typedef struct image_header {
	guint	ih_magic;               /* Image Header Magic Number    */
	guint	ih_hcrc;                /* Image Header CRC Checksum    */
	guint	ih_time;                /* Image Creation Timestamp     */
	guint	ih_size;                /* Image Data Size              */
	guint	ih_load;                /* Data  Load  Address          */
	guint	ih_ep;                  /* Entry Point Address          */
	guint	ih_dcrc;                /* Image Data CRC Checksum      */
	gchar	ih_os;                  /* Operating System             */
	gchar	ih_arch;                /* CPU architecture             */
	gchar	ih_type;                /* Image Type                   */
	gchar	ih_comp;                /* Compression Type             */
	gchar	ih_name[IH_NMLEN];      /* Image Name                   */
} image_header_t;

typedef struct _NF_IMG_SRC_INFO_T
{
	gint	ping_mtd_num;
	gint	pong_mtd_num;
	guint	data_len;
	guint	crc_check_len;
	gint	autoplace;
	gint	writeoob;
	gint	img_type;
} NF_IMG_SRC_INFO;

typedef struct _NF_FW_IMAGE_TAIL_T
{
	int tot_size;
	NF_IMG_SRC_INFO src_info[8];

} NF_FW_IMAGE_TAIL;

typedef struct _NF_FW_IMAGE_HEADER_T
{
	gchar	magic[4];                                // = "ITXS"
	image_header_t		fwheader;
                   
	gchar	model[64];
	gchar	vendor[32];
	gchar	lang[32]; 
	gchar	option[64];        
	gchar	version[64];
	guint	seq;
	gchar	reserved[4][32];

	guint	sec_cnt;
	image_header_t sec_header[16];
} NF_FW_IMAGE_HEADER;

typedef struct _NF_FW_IMAGE_LIST_T
{
	gchar	filename[256];
	NF_FW_IMAGE_HEADER   fwheader;
} NF_FW_IMAGE_LIST;

typedef struct _NF_FW_NAME_LIST_T
{
	gint loaderImg;
	gint fdtImg;
	gint atfImg;
	gint ubootImg;
	gint kerImg;
	gint ramdiskImg;
	gint filesysImg;
	gint logoImg;
	gint micomImg;
   
	//long name
	gint modelname;
	gint vendorname;
	gint lang;
	gint option;
	gint version; 
	gint outfilename;

	gchar loader_name[FW_MAX_IMAGE_NAME_LEN];
	gchar fdt_name[FW_MAX_IMAGE_NAME_LEN];
	gchar atf_name[FW_MAX_IMAGE_NAME_LEN];
	gchar uboot_name[FW_MAX_IMAGE_NAME_LEN];
	gchar ker_name[FW_MAX_IMAGE_NAME_LEN];
	gchar ramdisk_name[FW_MAX_IMAGE_NAME_LEN];
	gchar filesys_name[FW_MAX_IMAGE_NAME_LEN];
	gchar logo_name[FW_MAX_IMAGE_NAME_LEN];
	gchar micom_name[FW_MAX_IMAGE_NAME_LEN];

	//long name
	gchar str_model[FW_MAX_IMAGE_NAME_LEN];			//model name
	gchar str_vendor[FW_MAX_IMAGE_NAME_LEN];		//vendor name
	gchar str_language[FW_MAX_IMAGE_NAME_LEN];		//language
	gchar str_option[FW_MAX_IMAGE_NAME_LEN];
	gchar str_version[FW_MAX_IMAGE_NAME_LEN];		//version
	gchar str_outfile[FW_MAX_IMAGE_NAME_LEN];		//output file name

} NF_FW_NAME_LIST;

typedef struct _NF_FW_IMAGE_LIST_TABLE_T
{
	gchar   name[32];
	gint    ping_mtd_num;
	gint    pong_mtd_num;
	guint   data_len;
	guint   crc_check_len;
	guint   checksum;
	gint    autoplace;
	gint    writeoob;
	gint    img_type;
	guint   is_header_write;
	guint   rsvd1;
	guint   rsvd2;
} NF_FW_IMAGE_LIST_TABLE;

gboolean nf_util_fw_get_list( const char *path, NF_FW_IMAGE_LIST *list, guint req_cnt, guint *ret_cnt);
gboolean nf_util_fw_check_crc( const char *filename );

gboolean get_options(gint argc, gchar **argv);
gboolean create_image();
gboolean get_tail_infomation(NF_FW_IMAGE_LIST *fwimglist, NF_FW_IMAGE_LIST_TABLE *img_list_table);

/* test function */
gboolean image_read();
void hexa_print(guchar *dataBuf, guint offs);
void nf_fw_imgh_print(image_header_t *img_header);
int filesystem_open();
