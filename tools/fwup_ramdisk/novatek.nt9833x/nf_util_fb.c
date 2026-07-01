#if defined(ITX_FWUP_DRAW)

#include <unistd.h>
#include <string.h>
#include <fcntl.h>      //for open
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>

#include <glib.h>

#include "nf_param_app.h"
//#include "fwup_host.h"
#include "nf_util_fb.h"
#include "nf_util_fw_backup.h"

#include <itx_draw.h>		// driver/itx_draw

#if 0
static int g_init_draw=0;
#endif
static int g_fwup_prog=0;
static int g_fwup_prog_timer=1000000;

/*
	Gloval Function Definition
*/
static int nf_u_draw_thread(gpointer data);

int nf_u_fb_init(NF_UTIL_FB *fb)
{
	GError *error = NULL;
	GThread *thread_fb = NULL;

	fb->init_draw = FALSE;

	g_thread_init (NULL);
	thread_fb = g_thread_create ((GThreadFunc) nf_u_draw_thread, (gpointer)fb, 0, &error);
	if (thread_fb == NULL) {
		g_warning ("Error : %s", error->message);
		g_error_free (error);

		return FALSE;
	}

	return TRUE;
}

gboolean nf_u_draw_init(NF_UTIL_FB *fb)
{
	char bg_file_path[64]={0, }, txt_file_path[64]={0, };
	FILE *fp_bg=NULL, *fp_txt=NULL;
	int i=0, j=0, ret=0;

	fb->fd = open(DRV_FB_NAME, O_RDWR);
	if(fb->fd < 0) {
		printf("itx_draw Device Open Error!!! fd[%d]\n", fb->fd);
		return FALSE;
	}
	else {
		printf("itx_draw Device Open.. fd [%d]\n", fb->fd);
	}

	sprintf(bg_file_path, "%s/%s", BACKUP_DATA_PATH, FWUP_INSTALL_FILE_PROG_BG);
	sprintf(txt_file_path, "%s/%s", BACKUP_DATA_PATH, FWUP_INSTALL_FILE_PROG_TXT);

	if((fp_bg = fopen(bg_file_path, "r")) == NULL) {
		printf("File open error [%s]\n", bg_file_path);
		return FALSE;
	}

	if((fp_txt = fopen(txt_file_path, "r")) == NULL) {
		printf("File open error [%s]\n", txt_file_path);
		fclose(fp_bg);
		return FALSE;
	}

	i=0;
	while(fread(&fb->fb_data_bg[i], 1, 1, fp_bg) == 1)
	{
		i++;
		if(i > sizeof(fb->fb_data_bg)) {
			break;
		}
	}
	#if 0
		printf("File read finish.. [bg  -> %s] size[%d]\n", bg_file_path, i);
	#endif

	i=0;
	while(fread(&fb->fb_data_txt[i], 1, 1, fp_txt) == 1)
	{
		//printf("[%d]\n", i);
		i++;
		if(i > sizeof(fb->fb_data_txt)) {
			break;
		}
	}
	#if 0
		printf("File read finish.. [txt -> %s] size[%d]\n", txt_file_path, i);
	#endif

	#if 0
		fb->init_draw = FALSE;
	#else
		fb->init_draw = TRUE;
	#endif

	fclose(fp_txt);
	fclose(fp_bg);

	return TRUE;
}

gboolean nf_u_draw_prog(NF_UTIL_FB *fb, int prog)
{
	int ret=0, i=0;
	itx_draw_src src;
	#if defined(CHIP_NVT)
		FILE *fp=NULL;
		char file_path[64]={0, };
	#endif

	g_return_val_if_fail(fb->fb_data_bg != NULL, 0);
	g_return_val_if_fail(fb->fb_data_txt != NULL, 0);

	#if 0
		if(prog == 0) {
			return TRUE;
		}
	#endif

	memset(&src, 0x00, sizeof(src));

	src.bg_src = (u_int *)fb->fb_data_bg;
	src.txt_src = (u_int *)fb->fb_data_txt;
	src.prog = prog;
	#if defined(CHIP_NVT)
		src.locate_digit_w = 2750;
		src.locate_digit_l = 675;
		sprintf(file_path, "%s/%d.uyvy", IMAGE_DATA_PATH, prog);
		if((fp = fopen(file_path, "r")) == NULL) {
			printf("[%s] File open error [%s]\n", __FUNCTION__, file_path);
			return FALSE;
		}
		else {
			i=0;
			while(fread(&src.digit[i], 1, 1, fp) == 1)
			{
				i++;
				if(i > sizeof(src.digit)) {
					break;
				}
			}
			#if 0	
				printf("File read finish.. [Digit  -> %s] size[%d]\n", file_path, i);
			#endif
			fclose(fp);
		}
	#endif

	#if defined(CHIP_NVT)	// YUV
	ret=ioctl(fb->fd, ITX_DRAW_FWUP_PROG_YUV, &src);
	#else		// Hisilicon
	ret=ioctl(fb->fd, ITX_DRAW_FWUP_PROG, &src);
	#endif
	if(ret<0)
	{
		printf("[%s] Ioctl Error!!! ret[%d]\n", __FUNCTION__, ret);
		return FALSE;
	}

	return TRUE;
}

void nf_u_draw_set_prog_set_timer(int usec)
{
	g_fwup_prog_timer=usec;
}

void nf_u_draw_set_prog_status(int prog)
{
	g_fwup_prog = prog;
}

static int nf_u_draw_thread(gpointer data)
{
	int prog=0;
	static int prog_limit=0;
	NF_UTIL_FB *fb=(NF_UTIL_FB *)data;

	prog_limit = g_fwup_prog;
	while (prog <= 100) {
		usleep(g_fwup_prog_timer);
		if(!fb->init_draw) {
			continue;
		}

		if(prog_limit != g_fwup_prog) {
			prog = prog_limit;
			prog_limit = g_fwup_prog;
		}

		if(prog_limit >= prog) {
			nf_u_draw_prog(fb, prog++);
		}
	}

	return 0;
}
#endif

