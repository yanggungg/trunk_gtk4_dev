#include "nf_afx.h"

#include "support/color.h"
#include "support/nf_ui_image.h"
#include "support/event_loop.h"
#include "support/nf_ui_page_manager.h"
#include "support/util.h"

#include "tools/nf_ui_function.h"
#include "tools/nf_ui_tool.h"

#include "objects/nfobject.h"
#include "objects/nfwindow.h"
#include "objects/nffixed.h"
#include "objects/nftable.h"
#include "objects/nfbutton.h"
#include "objects/nflabel.h"
#include "objects/nfcombobox.h"
#include "objects/nfcheckbutton.h"
#include "objects/nflistbox.h"

#include "uxm.h"
#include "scm.h"
#include "ssm.h"
#include "smt.h"
#include "iux_msg.h"

#include "nf_audio_common.h"
#include "nf_audio_convert.h"

#include <dirent.h>

#define FILE_STRING_LENGTH					(256)
#define FILE_COUNT							(2)
#define FILE_SIZE							(1) //1MB

#define AUD_UP_WIN_SIZE_W					(652)
#define AUD_UP_WIN_SIZE_H					(448)

#define AUD_UP_WIN_SIZE_X					((DISPLAY_ACTIVE_WIDTH - AUD_UP_WIN_SIZE_W)/2)
#define AUD_UP_WIN_SIZE_Y					((DISPLAY_ACTIVE_HEIGHT - AUD_UP_WIN_SIZE_H)/2)

#define AUD_UP_TITLE_H						(36)

#define AUD_UP_LABEL_H						(40)

// <---- DEVICE
#define AUD_UP_DEV_LABEL_X					(26)
#define AUD_UP_DEV_LABEL_Y					(64)
#define AUD_UP_DEV_LABEL_W					(156)

#define AUD_UP_DEV_CELL_X					(AUD_UP_DEV_LABEL_X + AUD_UP_DEV_LABEL_W + 10)
#define AUD_UP_DEV_CELL_Y					(AUD_UP_DEV_LABEL_Y)
#define AUD_UP_DEV_CELL_W					(427)

// <---- FILE NAME
#define AUD_UP_FILE_LIST_NUM					(6)
#define AUD_UP_FILE_LIST_H					(41)

#define AUD_UP_FILE_LABEL_X					(AUD_UP_DEV_LABEL_X)
#define AUD_UP_FILE_LABEL_Y					(AUD_UP_DEV_LABEL_Y + AUD_UP_LABEL_H + 3)
#define AUD_UP_FILE_LABEL_W					(AUD_UP_DEV_LABEL_W)

#define AUD_UP_FILE_CELL_X					(AUD_UP_DEV_CELL_X)
#define AUD_UP_FILE_CELL_Y					(AUD_UP_FILE_LABEL_Y)
#define AUD_UP_FILE_CELL_W					(AUD_UP_DEV_CELL_W)
#define AUD_UP_FILE_CELL_H					(AUD_UP_FILE_LIST_NUM*AUD_UP_FILE_LIST_H)

// <---- UPLOAD, CLOSE BUTTON
#define AUD_UP_LOAD_BTN_X					(146)
#define AUD_UP_LOAD_BTN_Y					(AUD_UP_WIN_SIZE_H - 74)
#define AUD_UP_LOAD_BTN_W					(174)

#define AUD_UP_CLOSE_BTN_X					(AUD_UP_LOAD_BTN_X + AUD_UP_LOAD_BTN_W + 6)
#define AUD_UP_CLOSE_BTN_Y					(AUD_UP_LOAD_BTN_Y)
#define AUD_UP_CLOSE_BTN_W					(174)



static NFWINDOW *g_curwnd = 0;
static NFOBJECT *dev_obj = NULL;
static NFOBJECT *audio_list_obj = NULL;
static NFOBJECT *upload_obj = NULL;
static NFOBJECT *wait_pop = NULL;
static NFOBJECT *aud_win;

static gchar (*g_file)[FILE_STRING_LENGTH];
static guint g_fileCnt = 0;
static gint g_media_cnt;
static MEDIA_INFO_T	*g_media_info;


static void _create_waitbox(void)
{
	wait_pop = nftool_mbox_wait(g_curwnd, "WAIT", "Please wait...");
}

static void _remove_waitbox(void)
{
	if(wait_pop)
	{
		nftool_remove_waitbox(wait_pop);
		wait_pop = NULL;
	}
}

static void AudioPopup_Destroy(NFOBJECT *obj)
{
	NFOBJECT *topwin;

	topwin = nfui_nfobject_get_top(obj);
	
	nfui_nfobject_hide(topwin);

	nftool_destroy_setup_window(topwin);
}

static void init_file(gchar (*file)[FILE_STRING_LENGTH])
{
	guint i;

	if(g_file) g_file = NULL;
	if(g_fileCnt) g_fileCnt = 0;

	if(file != NULL) {
		g_file = file;

		for(i=0; i<FILE_COUNT; i++) {
			if(strlen(g_file[i]))
				g_fileCnt++;
		}
	}
}

static gint add_file(gchar *file) 
{
	gint i;

	if(file) {
		if(g_fileCnt < FILE_COUNT) {
			for(i=0; i<=g_fileCnt; i++) {
				if(!strcmp(g_file[i], file))
					return 2;
			}

			g_stpcpy(g_file[g_fileCnt], file);
			g_fileCnt += 1;

			return 1;
		}
	}
	return 0;
}

static void _update_dev_list(void)
{
	guint i, cnt = 0;

	if (g_media_info)
	{
		scm_free_media_list(g_media_info);
		nfui_combobox_remove_all(dev_obj);
	}

	g_media_cnt = 0;	
	g_media_info = scm_new_media_list(&g_media_cnt);

	for (i = 0; i < g_media_cnt; i++)
	{
		if (scm_get_media_type(g_media_info[i].id) == MTYPE_USB)
		{
			nfui_combobox_append_data(dev_obj, g_media_info[i].title);
			cnt++;

			g_message("%s, %d, i:%d, id:%d, name:%s", __FUNCTION__, __LINE__, i, g_media_info[i].id, g_media_info[i].title);
		}
	}

	if (cnt == 0)
	{
		nfui_combobox_append_data(dev_obj, "NONE");
		nfui_nfobject_disable(audio_list_obj);				
		nfui_nfobject_disable(upload_obj);
	}
	else
	{
		nfui_nfobject_enable(audio_list_obj);				
		nfui_nfobject_enable(upload_obj);
	}

	nfui_signal_emit(dev_obj, GDK_EXPOSE, TRUE);
	nfui_signal_emit(audio_list_obj, GDK_EXPOSE, TRUE);
	nfui_signal_emit(upload_obj, GDK_EXPOSE, TRUE);

	nfui_make_key_hierarchy((NFWINDOW*)aud_win);

}

static void _update_audio_file_list(void)
{
	guint i;
	gchar *dev = NULL;

	gchar **audio_list;
	gint audio_cnt;

	if (nfui_nfobject_is_shown(audio_list_obj) == FALSE)	return;

	dev = nfui_combobox_get_value(NF_COMBOBOX(dev_obj));

	for (i = 0; i < g_media_cnt; i++)
	{
		if(!strcmp(dev, g_media_info[i].title))
			break;
	}

	if (i == g_media_cnt)
	{
		g_warning("%s, %d, g_media_cnt:%d, didn't find usb device", __FUNCTION__, __LINE__, g_media_cnt);
		return;
	}
	audio_list = scm_new_audio_list(g_media_info[i].id, &audio_cnt);

	nfui_listbox_delete_all(NF_LISTBOX(audio_list_obj));

	if ((audio_cnt > 0) && (audio_list != NULL))
	{
		for(i = 0; i < audio_cnt; i++)
		{
			nfui_listbox_set_text(NF_LISTBOX(audio_list_obj), &(audio_list[i]));
		}

		scm_free_fw_list(audio_list);
	}
		
	nfui_signal_emit(audio_list_obj, GDK_EXPOSE, TRUE);
}


static void _update_info_dev_changed(void)
{
	_update_dev_list();
	_update_audio_file_list();
}

static gint _get_mounted_path(gchar *mnt_path, int path_len)
{
	gchar *dev = NULL;
	guint i;

    if (nfui_nfobject_is_shown(audio_list_obj) == FALSE) return -1;

	dev = nfui_combobox_get_value(NF_COMBOBOX(dev_obj));

	for (i = 0; i < g_media_cnt; i++)
	{
		if(!strcmp(dev, g_media_info[i].title))
			break;
	}

	if (i == g_media_cnt)
	{
		g_warning("%s, %d, media_cnt:%d, didn't find usb device", __FUNCTION__, __LINE__, g_media_cnt);
		return -1;
	}

	scm_get_mounted_path(g_media_info[i].id, mnt_path, path_len);

    return 0;
}

static gint _get_focused_file(gchar *file_name)
{
    const gchar *text;
    if (nfui_nfobject_is_shown(audio_list_obj) == FALSE) return -1;
    text = nfui_listbox_get_focus_text((NFLISTBOX*)audio_list_obj, 0);
    if (text == NULL) return -1;
    g_strlcpy(file_name, text, 128);
    return 0;
}

static gboolean post_device_event_handler(NFOBJECT *obj, GdkEvent *evt, gpointer data)
{
	if(evt->type == NFEVENT_COMBOBOX_CHANGED) {
		_update_audio_file_list();
	}

	return FALSE;
}

static gboolean post_uploadbutton_event_handler(NFOBJECT *obj, GdkEvent *evt, gpointer data)
{
	if(evt->type == GDK_BUTTON_RELEASE)
	{
		if(evt->button.button == MOUSE_RIGTH_BUTTON) return FALSE;

		gint pos_x, pos_y, width;
		gboolean ret;

		if(nfui_listbox_get_focus_text((NFLISTBOX*)audio_list_obj, 0) == NULL)
			return FALSE;

		ret = nftool_mbox(g_curwnd, "CONFIRM", "Do you want to upload an audio file?", NFTOOL_MB_OKCANCEL);

		if(ret == NFTOOL_MB_OK)
		{
			gchar strBuf[256];
			char mount_path[128];
			char file_name[128];
			char full_name[256];
			char dest_name[256];
			FILE    *fp_sour;
			struct   stat  file_info;
			gint ret;

            memset(mount_path, 0x00, sizeof(mount_path));
			ret = _get_mounted_path(mount_path, sizeof(mount_path));
			if (ret == -1) return FALSE;

            memset(file_name, 0x00, sizeof(file_name));
			ret = _get_focused_file(file_name);
			if (ret == -1) return FALSE;

			memset(full_name, 0x00, sizeof(full_name));
			g_sprintf(full_name, "%s/%s", mount_path, file_name);
			g_sprintf(dest_name, NF_AUDIO_DIR "%s", file_name);
			mkdir(NF_AUDIO_DIR, 0755);

			{
				char ulaw_check[256];
				char *dot;
				snprintf(ulaw_check, sizeof(ulaw_check), "%s", dest_name);
				dot = strrchr(ulaw_check, '.');
				if (dot) strcpy(dot, ".ulaw");

				if (!access(ulaw_check, F_OK))
				{
					snprintf(strBuf, sizeof(strBuf)-1, "'%s' already exists.\nOverwrite?", file_name);
					if (nftool_mbox(g_curwnd, "WARNING", strBuf, NFTOOL_MB_OKCANCEL) != NFTOOL_MB_OK)
						return FALSE;
				}
				else
				{
					if (g_fileCnt >= FILE_COUNT)
					{
						snprintf(strBuf, sizeof(strBuf)-1, "Maximum %d audio files allowed.", FILE_COUNT);
						nftool_mbox(g_curwnd, "NOTICE", strBuf, NFTOOL_MB_OK);
						return FALSE;
					}
				}
			}

			if ((fp_sour  = fopen(full_name, "r")) == NULL)
			{
				g_message("file(r) open error");
				return FALSE;
			}
			else
			{
				if (stat(full_name, &file_info) != 0)
				{
					g_message("stat error: %s", full_name);
					fclose(fp_sour);
					return FALSE;
				}

				if(file_info.st_size > (FILE_SIZE * 1024 * 1024))
				{
					g_message("file upload fail(file size: %d)", file_info.st_size);
					snprintf(strBuf, sizeof(strBuf)-1, lookup_string("The uploadable audio file size is %dMB."), FILE_SIZE);
					nftool_mbox(g_curwnd, "ERROR", strBuf, NFTOOL_MB_OK);
					fclose(fp_sour);
					return FALSE;
				}
				fclose(fp_sour);
			}

			_create_waitbox();
			gtk_main_iteration_do(FALSE);

			{
				char ulaw_dest[256];
				char *dot;
				snprintf(ulaw_dest, sizeof(ulaw_dest), "%s", dest_name);
				dot = strrchr(ulaw_dest, '.');
				if (dot) strcpy(dot, ".ulaw");
				if (nf_wav_to_ulaw_file(full_name, ulaw_dest) < 0)
				{
					_remove_waitbox();
					nftool_mbox(g_curwnd, "ERROR", "Unsupported audio format. Use a 16-bit PCM WAV file.", NFTOOL_MB_OK);
					return FALSE;
				}
			}

			{
				char ulaw_name[256];
				char *dot;
				snprintf(ulaw_name, sizeof(ulaw_name), "%s", file_name);
				dot = strrchr(ulaw_name, '.');
				if (dot) strcpy(dot, ".ulaw");
				add_file(ulaw_name);
			}
			_remove_waitbox();
EXIT:
			nftool_mbox_auto(g_curwnd, 1, "NOTICE", "File is uploaded.");
			AudioPopup_Destroy(obj);
		}
		else if(ret == NFTOOL_MB_CANCEL)
		{
			return FALSE;
		}

	}

	return FALSE;
}

static gboolean post_closebutton_event_handler(NFOBJECT *obj, GdkEvent *evt, gpointer data)
{
	NFOBJECT *topwin;

	if(evt->type == GDK_BUTTON_RELEASE)
	{
		if(evt->button.button == MOUSE_RIGTH_BUTTON) return FALSE;

		topwin = nfui_nfobject_get_top(obj);
		nftool_destroy_setup_window(topwin);
	}

	return FALSE;
}

static gboolean pre_main_fixed_event_handler(NFOBJECT *obj, GdkEvent *event, gpointer data)
{
	GdkDrawable *drawable = NULL;
	GdkGC *gc;
    GdkPixbuf *pbuf = NULL;
    gint size_w, size_h;

	switch(event->type) {
		case GDK_EXPOSE:
		{
    		drawable = nfui_nfobject_get_window(obj);
    		gc = nfui_nfobject_get_gc(obj);

            nfui_nfobject_get_size(obj, &size_w, &size_h);
            pbuf = nfui_get_popup_pixbuf_composite(MK_IMG_POPUP_BG, size_w, size_h);
            nfutil_draw_pixbuf(drawable, gc, pbuf, (gint)obj->x, (gint)obj->y, -1, -1, NFALIGN_LEFT, 0);
        
    		nfui_nfobject_gc_unref(gc);
    	}
		break;

		case GDK_BUTTON_RELEASE:
		break;					

		case GDK_DELETE:
		{
            nfui_nfobject_get_size(obj, &size_w, &size_h);
            nfui_unref_popup_pixbuf(MK_IMG_POPUP_BG, size_w, size_h);
		
			uxm_unreg_imsg_event(obj, INFY_MEDIA_STATUS_CHANGED);
			
			if (g_media_info)
			{
				scm_free_media_list(g_media_info);
				g_media_info = 0;
			}

		}
		break;

		case INFY_MEDIA_STATUS_CHANGED:
			_update_info_dev_changed();
		break;

		default:
		break;
	}

	return FALSE;
}

static gboolean post_main_win_event_handler(NFOBJECT *obj, GdkEvent *evt, gpointer data)
{
	if(evt->type == GDK_DELETE)
	{
		g_curwnd = 0;
		gtk_main_quit();
	}

	return FALSE;
}

void VW_System_AudioUpload_Open(NFWINDOW *parent, gchar (*file)[FILE_STRING_LENGTH])
{
	NFOBJECT *main_fixed;
	NFOBJECT *obj;

	guint lc_size[] = {AUD_UP_FILE_CELL_W, };
	guint li_size_w, li_size_h;
	guint i;
	gchar strBuf[128];

	init_file(file);

// <---- WINDOW
	aud_win = (NFOBJECT*)nfui_nfwindow_new(parent, AUD_UP_WIN_SIZE_X, AUD_UP_WIN_SIZE_Y, AUD_UP_WIN_SIZE_W, AUD_UP_WIN_SIZE_H);
	g_curwnd = aud_win;
	nfui_nfobject_modify_bg(aud_win, NFOBJECT_STATE_NORMAL, COLOR_IDX(200));
	nfui_regi_post_event_callback(aud_win, post_main_win_event_handler);

// <---- FIXED
	main_fixed = (NFOBJECT*)nfui_nffixed_new();
	nfui_nfobject_set_size(main_fixed, AUD_UP_WIN_SIZE_W, AUD_UP_WIN_SIZE_H);
	nfui_regi_pre_event_callback(main_fixed, pre_main_fixed_event_handler);
	nfui_nfobject_show(main_fixed);

// <---- TITLE
	obj = (NFOBJECT*)nfui_nflabel_new_with_pango_font("LOAD", nffont_get_pango_font(NFFONT_LARGE_SEMI), COLOR_IDX(205));
	nfui_nfobject_set_size(obj, 500, AUD_UP_TITLE_H);
	nfui_nflabel_set_align((NFLABEL*)obj, NFALIGN_CENTER, 0);
	nfui_nfobject_use_focus(obj, NFOBJECT_FOCUS_OFF);
	nfui_nfobject_show(obj);
	nfui_nffixed_put((NFFIXED*)main_fixed, obj, 76, 4);

// <---- DEVICE
	obj = (NFOBJECT*)nfui_nflabel_new_with_pango_font("USB", nffont_get_pango_font(NFFONT_MEDIUM_SEMI), COLOR_IDX(292));
	nfui_nflabel_set_align((NFLABEL*)obj, NFALIGN_LEFT, 0);
	nfui_nfobject_set_size(obj, AUD_UP_DEV_LABEL_W, AUD_UP_LABEL_H);
	nfui_nfobject_use_focus(obj, NFOBJECT_FOCUS_OFF);
	nfui_nfobject_show(obj);
	nfui_nffixed_put((NFFIXED*)main_fixed, obj, AUD_UP_DEV_LABEL_X, AUD_UP_DEV_LABEL_Y);

	dev_obj = nfui_combobox_new(NULL, 0, 0);
	nfui_combobox_set_skin_type(NF_COMBOBOX(dev_obj), NFCOMBOBOX_TYPE_POPUP_1);
	nfui_nfobject_set_size(dev_obj, AUD_UP_DEV_CELL_W, AUD_UP_LABEL_H);
	nfui_nfobject_show(dev_obj);
	nfui_nffixed_put((NFFIXED*)main_fixed, dev_obj, AUD_UP_DEV_CELL_X, AUD_UP_DEV_CELL_Y);
	nfui_regi_post_event_callback(dev_obj, post_device_event_handler);

// <---- DATA FILE
	obj = (NFOBJECT*)nfui_nflabel_new_with_pango_font("AUDIO LIST", nffont_get_pango_font(NFFONT_MEDIUM_SEMI), COLOR_IDX(292));
	nfui_nflabel_set_align((NFLABEL*)obj, NFALIGN_LEFT, 0);
	nfui_nfobject_set_size(obj, AUD_UP_FILE_LABEL_W, AUD_UP_LABEL_H);
	nfui_nfobject_use_focus(obj, NFOBJECT_FOCUS_OFF);
	nfui_nfobject_show(obj);
	nfui_nffixed_put((NFFIXED*)main_fixed, obj, AUD_UP_FILE_LABEL_X, AUD_UP_FILE_LABEL_Y);
	
	nfui_get_image_size(IMG_N_SCROLL_UP, &li_size_w, &li_size_h);	
    lc_size[0] -= li_size_w;
	
	audio_list_obj = nfui_listbox_new(1, lc_size, 40);	
	nfui_listbox_set_skin_type(NF_LISTBOX(audio_list_obj), NFLISTBOX_TYPE_POPUP_1);
	nfui_listbox_set_pango_font(NF_LISTBOX(audio_list_obj), nffont_get_pango_font(NFFONT_MEDIUM_SEMI));
    nfui_listbox_support_multi_lang(NF_LISTBOX(audio_list_obj), FALSE);
	nfui_nfobject_set_size(audio_list_obj, AUD_UP_FILE_CELL_W, AUD_UP_FILE_CELL_H);
	nfui_nfobject_modify_bg(audio_list_obj, NFOBJECT_STATE_NORMAL, COLOR_IDX(230));
	nfui_nfobject_use_focus(audio_list_obj, NFOBJECT_FOCUS_ON);
	nfui_nfobject_show(audio_list_obj);
	nfui_nffixed_put((NFFIXED*)main_fixed, audio_list_obj, AUD_UP_FILE_CELL_X, AUD_UP_FILE_CELL_Y);


// <---- UPLOAD BUTTON
	upload_obj = nftool_normal_button_create_type1("UPLOAD", AUD_UP_LOAD_BTN_W);
	nfui_nfbutton_set_font_alignment(NF_BUTTON(upload_obj), NFALIGN_CENTER, 0);
	nfui_nfobject_show(upload_obj);
	nfui_nffixed_put((NFFIXED*)main_fixed, upload_obj, AUD_UP_LOAD_BTN_X, AUD_UP_LOAD_BTN_Y);
	nfui_regi_post_event_callback(upload_obj, post_uploadbutton_event_handler);

// <---- CLOSE BUTTON
	obj = nftool_normal_button_create_type1("CLOSE", AUD_UP_CLOSE_BTN_W);
	nfui_nfbutton_set_font_alignment(NF_BUTTON(obj), NFALIGN_CENTER, 0);
	nfui_nfobject_show(obj);
	nfui_nffixed_put((NFFIXED*)main_fixed, obj, AUD_UP_CLOSE_BTN_X, AUD_UP_CLOSE_BTN_Y);
	nfui_regi_post_event_callback(obj, post_closebutton_event_handler);

	
	nfui_nfwindow_add((NFWINDOW*)aud_win, main_fixed);
	nfui_run_main_event_handler(aud_win);
	nfui_nfobject_show(aud_win);

	_update_info_dev_changed();
	
	uxm_reg_imsg_event(main_fixed, INFY_MEDIA_STATUS_CHANGED);

	/* set for key navi */
	nfui_make_key_hierarchy((NFWINDOW*)aud_win);
	nfui_set_key_focus(upload_obj, TRUE);

	nfui_page_open(PGID_SYS_AUDIO_UP, aud_win, NULL);

	gtk_main();
	
	nfui_page_close(PGID_SYS_AUDIO_UP, aud_win);
}




