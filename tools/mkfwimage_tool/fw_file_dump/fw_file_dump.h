#include <glib.h>


typedef unsigned int __u32;

#define SWAP_LONG(x) \
                ((__u32)( \
                (((__u32)(x) & (__u32)0x000000ffUL) << 24) | \
                (((__u32)(x) & (__u32)0x0000ff00UL) <<  8) | \
                (((__u32)(x) & (__u32)0x00ff0000UL) >>  8) | \
                (((__u32)(x) & (__u32)0xff000000UL) >> 24) ))


#define     fw_ntohl(a)     SWAP_LONG(a)
#define     fw_htonl(a)     SWAP_LONG(a)


#define IH_NMLEN            32  /* Image Name Length */
#define IH_MAGIC            0x27051900
typedef struct image_header {
    guint   ih_magic;               /* Image Header Magic Number    */
    guint   ih_hcrc;                /* Image Header CRC Checksum    */
    guint   ih_time;                /* Image Creation Timestamp     */
    guint   ih_size;                /* Image Data Size              */
    guint   ih_load;                /* Data  Load  Address          */
    guint   ih_ep;                  /* Entry Point Address          */
    guint   ih_dcrc;                /* Image Data CRC Checksum      */
    gchar   ih_os;                  /* Operating System             */
    gchar   ih_arch;                /* CPU architecture             */
    gchar   ih_type;                /* Image Type                   */
    gchar   ih_comp;                /* Compression Type             */
    gchar   ih_name[IH_NMLEN];      /* Image Name                   */
} image_header_t;

#define FW_MAGIC_S          "ITXS"

typedef struct _NF_FW_IMAGE_HEADER_T
{
    gchar   magic[4];                                // = "ITXS"
    image_header_t      fwheader;

    gchar   model[64];
    gchar   vendor[32];
    gchar   lang[32];
    gchar   option[64];
    gchar   version[64];
    guint   seq;
    gchar   reserved[4][32];

    guint   sec_cnt;
    image_header_t sec_header[16];
} NF_FW_IMAGE_HEADER;

typedef struct _NF_FW_IMAGE_LIST_T
{
    gchar   filename[256];
    NF_FW_IMAGE_HEADER   fwheader;
} NF_FW_IMAGE_LIST;

#define IMAGE_TABLE_MAX_NUM			16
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
	gint    is_header_write;
	guint   rsvd1;
	guint   rsvd2;
} NF_FW_IMAGE_LIST_TABLE;

gboolean fw_dump_fw_file_read(gchar* filename);
void fw_dump_imgh_print(image_header_t *img_header);
void fw_dump_firmwareheader_print(NF_FW_IMAGE_LIST *imglist);
void fw_dump_tail_info(NF_FW_IMAGE_LIST_TABLE *tail_info, gint sect_cnt);
