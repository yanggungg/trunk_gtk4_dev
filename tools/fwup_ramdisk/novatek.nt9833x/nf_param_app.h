#ifndef __NF_PARAM_APP_H__
#define __NF_PARAM_APP_H__

#define NF_APP_PARAM_MAGIC          "ITXA"
#define MAX_APP_PARAM_LEN 64

typedef struct _ITX_DDC_INFO_DUAL_DISP_T
{
	guint is_prev;
	guint output_mode;
	guint vga;
	guint hdmi;
	gint    dual_type;
	gint    monitor_main;
	gint    reserved;
} ITX_DDC_INFO_DUAL_DISP;

typedef struct _NF_SYSMAN_APP_PARAM_T
{
	gchar   magic[4];
	gint    is_normal;
	gint    is_upgrade;
	gint    is_pal;

	gchar   disk_info[4][20+40+1];
	guint   ddc_info[5];
	guchar  ddc_raw_data_vga[128+512];
	guchar  ddc_raw_data_hdmi[128+512];

	int     rsvd0[8];

	ITX_DDC_INFO_DUAL_DISP info_dual_disp;
	int     is_dual;

	gint    rsvd[4];

	guint val_aux;
	guint val_res;          // vga
	guint val_res_hdmi;     // for dual display

	guint fwup_magic_key;
	guint fwup_status;
	guint fwup_backup_size;
	char fw_file_name[MAX_APP_PARAM_LEN+MAX_APP_PARAM_LEN];
	char db_file_name[MAX_APP_PARAM_LEN];
	guint ipaddr;
	guint gateway;
	guint netmask;
	guint dns1;
	guint dns2;

	// guint is_enable_serial;
	guint is_micom_up;

#if defined(ITX_NAND_512M)
	guchar  reserved[168 + 2048];
#elif defined(ITX_NAND_128M) || defined(ITX_NAND_256M)
	guchar  reserved[168];
#endif

}NF_SYSMAN_APP_PARAM;

gboolean fwup_set_app_param(NF_SYSMAN_APP_PARAM *app_param);
gboolean fwup_get_app_param(NF_SYSMAN_APP_PARAM *app_param);
gboolean fwup_set_app_param_fwup_status(guint fwup_status);
gboolean fwup_set_app_param_micom(guint is_up);
guint fwup_get_app_param_fwup_status(void);
void nf_u_param_app_dump(NF_SYSMAN_APP_PARAM *app_param);

#endif

