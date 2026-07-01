
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <glib/gprintf.h>
#include <glib.h>
#include <assert.h>

static int _translate_value(char *inBuf, char *outBuf)
{
	if (!strlen(inBuf))
	{
		strcpy(outBuf, "N/A");
	}	
	if (!strcmp(inBuf, "TRUE"))
	{
		strcpy(outBuf, "1");
	}
	else if (!strcmp(inBuf, "FALSE"))
	{
		strcpy(outBuf, "0");
	}
	else
	{
		strcpy(outBuf, inBuf);
	}

	return 0;
}

static int _get_tmpenv_value(FILE *fp, char *key, char *value)
{
	char *line = 0, *p;
	size_t len = 0;
	ssize_t read = 0;
	char strBuf[128];

	memset(strBuf, 0x00, sizeof(strBuf));

	fseek(fp, 0, SEEK_SET);

	while ((read = getline(&line, &len, fp)) != -1)
	{
		if (strstr(line, key)) 
		{
			p = strstr(line, "val=");
			p += 5;
			strncpy(strBuf, p, strstr(p,"}")-p);
			break;
		}
	}

//	g_message("%s, %d, key:%s, strBuf:%s", __FUNCTION__, __LINE__, key, strBuf);

	_translate_value(strBuf, value);
//	g_message("%s, %d, key:%s, value:%s", __FUNCTION__, __LINE__, key, value);

	free(line);
	return 0;
}

static int _get_sysdb_value(FILE *fp, char *key, char *value)
{
	char *line = 0, *p;
	size_t len = 0;
	ssize_t read = 0;
	char strBuf[128];

	memset(strBuf, 0x00, sizeof(strBuf));

	fseek(fp, 0, SEEK_SET);

	while ((read = getline(&line, &len, fp)) != -1)
	{
		if (strstr(line, key)) 
		{
			p = strstr(line, "val=");
			p += 5;
			strncpy(strBuf, p, strstr(p,"\"")-p);
			break;
		}
	}

//	g_message("%s, %d, key:%s, strBuf:%s", __FUNCTION__, __LINE__, key, strBuf);

	_translate_value(strBuf, value);
//	g_message("%s, %d, key:%s, value:%s", __FUNCTION__, __LINE__, key, value);

	free(line);
	return 0;
}

static int _get_oem_string(FILE *fp, char *model, char *channel, char *vendor)
{
	_get_tmpenv_value(fp, "model", model);
	_get_tmpenv_value(fp, "channel", channel);
	_get_tmpenv_value(fp, "vendor", vendor);	
	return 0;
}

static int _check_validity_bootlogo_path(char *value, char *validity)
{
	char cur_path[512];
	char full_path[512];

	if (strlen(value))
	{
		getcwd(cur_path, 511);		
		chdir("../../RELEASE_BINARY");
		getcwd(full_path, 511);
		strcat(full_path, "/");
		strcat(full_path, value);	
		chdir(cur_path);

		if (access(full_path, F_OK) != -1) strcpy(validity, "[ YES ]");
		else strcpy(validity, "[ NO ]");
	}
	else
	{
		strcpy(validity, "[ N/A ]");
	}

	return 0;
}

static int _check_validity_data_path(char *value, char *validity)
{
	char cur_path[512];
	char full_path[512];

	if (strlen(value))
	{
		getcwd(cur_path, 511);		
		chdir("../..");
		getcwd(full_path, 511);
		strcat(full_path, "/");
		strcat(full_path, value);	
		chdir(cur_path);

		if (access(full_path, F_OK) != -1) strcpy(validity, "[ YES ]");
		else strcpy(validity, "[ NO ]");
	}
	else
	{
		strcpy(validity, "[ N/A ]");
	}

	return 0;
}

static int _get_bootlogo_path_string(FILE *fp, char *str)
{
	char value[128];
	char validity[16];

	memset(value, 0x00, sizeof(value));	
	memset(validity, 0x00, sizeof(validity));	

	_get_tmpenv_value(fp, "bootlogo_path", value);
	g_sprintf(str, "BOOTLOGO PATH = [ %s ]", value);
	_check_validity_bootlogo_path(value, validity);
	strcat(str, validity);
	strcat(str, "\n");	
	return 0;
}

static int _get_timelinelogo_path_string(FILE *fp, char *str)
{
	char value[128];		
	char validity[16];

	memset(value, 0x00, sizeof(value));	
	memset(validity, 0x00, sizeof(validity));

	_get_tmpenv_value(fp, "res_path", value);
	strcat(value, "/logo.png");	
	g_sprintf(str, "TIMELINE LOGO PATH = [ %s ]", value);
	_check_validity_data_path(value, validity);
	strcat(str, validity);
	strcat(str, "\n");	
	return 0;
}

static int _get_png_path_string(FILE *fp, char *str)
{
	char value[128];		
	char validity[16];

	memset(value, 0x00, sizeof(value));	
	memset(validity, 0x00, sizeof(validity));

	_get_tmpenv_value(fp, "png_path", value);
	g_sprintf(str, "PNG PATH = [ %s ]", value);
	_check_validity_data_path(value, validity);
	strcat(str, validity);
	strcat(str, "\n");		
	return 0;
}

static int _get_res_path_string(FILE *fp, char *str)
{
	char value[128];		
	char validity[16];

	memset(value, 0x00, sizeof(value));	
	memset(validity, 0x00, sizeof(validity));

	_get_tmpenv_value(fp, "res_path", value);
	g_sprintf(str, "RES PATH = [ %s ]", value);
	_check_validity_data_path(value, validity);
	strcat(str, validity);
	strcat(str, "\n");	
	return 0;
}

static int _get_colorcfg_path_string(FILE *fp, char *str)
{
	char value[128];		
	char validity[16];

	memset(value, 0x00, sizeof(value));	
	memset(validity, 0x00, sizeof(validity));

	_get_tmpenv_value(fp, "colorcfg_path", value);
	g_sprintf(str, "COLORCFG PATH = [ %s ]", value);
	_check_validity_data_path(value, validity);
	strcat(str, validity);
	strcat(str, "\n");		
	return 0;
}

static int _get_dhcp_string(FILE *fp, char *str)
{
	const char *onoff_str[] = {"OFF", "ON"};
	char value[128];
	int idx = 0;
	
	memset(value, 0x00, sizeof(value));
	_get_sysdb_value(fp, "net.proto.dhcpon", value);

	idx = atoi(value);
	g_sprintf(str, "DHCP = [ %s ]\n", onoff_str[idx]);
	return 0;
}

static int _get_date_format_string(FILE *fp, char *str)
{
	const char *date_str[] = {
		"YYYY/MM/DD",
		"MM/DD/YYYY",
		"DD/MM/YYYY"
	};
	char value[128];	
	int idx = 0;

	memset(value, 0x00, sizeof(value));	
	_get_sysdb_value(fp, "sys.date.dateform", value);

	idx = atoi(value);
	g_sprintf(str, "DATE FORMAT = [ %s ]\n", date_str[idx]);
	return 0;
}

static int _get_time_format_string(FILE *fp, char *str)
{
	const char *time_str[] = {
		"24 HOUR",
		"AM / PM"
	};
	char value[128];		
	int idx = 0;

	memset(value, 0x00, sizeof(value));	
	_get_sysdb_value(fp, "sys.date.timeform", value);

	idx = atoi(value);
	g_sprintf(str, "TIME FORMAT = [ %s ]\n", time_str[idx]);
	return 0;
}

static int _get_timezone_string(FILE *fp, char *str)
{
	const char *timezone_str[] = {
	/* 00 */	 "GMT-12:00 ",
	/* 01 */	 "GMT-11:00 Pacific/Midway",		
	/* 02 */	 "GMT-10:00 Pacific/Hawaii",
	/* 03 */	 "GMT-09:00 America/Anchorage",
	/* 04 */	 "GMT-08:00 America/LA",
	/* 05 */	 "GMT-07:00 America/Phoenix",
	/* 06 */	 "GMT-06:00 America/CST",
	/* 07 */	 "GMT-05:00 America/EST",
	/* 08 */	 "GMT-04:00 America/Halifax",
	/* 09 */	 "GMT-03:30 America/St_Johns",
	/* 10 */	 "GMT-03:00 America/Sao_Paulo",
	/* 11 */	 "GMT-02:00 Mid Atlantic",
	/* 12 */	 "GMT-01:00 Atlantic/Azores",
	/* 13 */	 "GMT+00:00 Europe/London",
	/* 14 */	 "GMT+01:00 Europe/Berlin",
	/* 15 */	 "GMT+02:00 Europe/Istanbul",
	/* 16 */	 "GMT+02:00 Africa/Cairo",
	/* 17 */	 "GMT+03:00 Europe/Moscow",
	/* 18 */	 "GMT+03:30 Asia/Tehran",
	/* 19 */	 "GMT+04:00 Asia/Muscat",
	/* 20 */	 "GMT+04:30 Asia/Kabul",
	/* 21 */	 "GMT+05:00 Asia/Karachi",
	/* 22 */	 "GMT+05:30 Asia/Calcutta",
	/* 23 */	 "GMT+05:45 Asia/Katmandu",
	/* 24 */	 "GMT+06:00 Asia/Dhaka",
	/* 25 */	 "GMT+06:30 Asia/Rangoon",
	/* 26 */	 "GMT+07:00 Asia/Bangkok",
	/* 27 */	 "GMT+08:00 Asia/Beijing",
	/* 28 */	 "GMT+09:00 Asia/Tokyo",
	/* 29 */	 "GMT+09:00 Asia/Seoul",
	/* 30 */	 "GMT+09:30 Australia/Darwin",
	/* 31 */	 "GMT+09:30 Australia/Adelaide",
	/* 32 */	 "GMT+10:00 Australia/Brisbane",
	/* 33 */	 "GMT+11:00 Pacific/Noumea",
	/* 34 */	 "GMT+12:00 Newzealand",
	/* 35 */	 "GMT+08:00 Australia/Perth",
	/* 36 */	 "GMT+02:00 Middle East/Jordan",		
	/* 37 */	 "GMT+02:00 Middle East/Lebanon",
	/* 38 */	 "GMT+02:00 Middle East/Syria",
	/* 39 */	 "GMT+03:00 Middle East/SaudiArabia" ,
	/* 40 */	 "GMT+03:00 Middle East/Iraq",
	/* 41 */	 "GMT+03:30 Middle East/Iran",
	/* 42 */	 "GMT+04:00 Middle East/UAE",
	/* 43 */	 "GMT+10:00 Australia/Sydney",
	/* 44 */     "GMT-07:00 America/Edmonton"
	};
	char value[128];	
	int idx = 0;

	memset(value, 0x00, sizeof(value));	
	_get_sysdb_value(fp, "sys.date.tz_index", value);

	idx = atoi(value);
	g_sprintf(str, "TIMEZONE = [ %s ]\n", timezone_str[idx]);
	return 0;
}

static int _get_dst_string(FILE *fp, char *str)
{
	const char *onoff_str[] = {"OFF", "ON"};
	char value[128];	
	int idx = 0;

	memset(value, 0x00, sizeof(value));	
	_get_sysdb_value(fp, "sys.date.daylight", value);

	idx = atoi(value);
	g_sprintf(str, "DST = [ %s ]\n", onoff_str[idx]);
	return 0;
}

static int _get_ac_power_freq_string(FILE *fp, char *str)
{
	const char *freq_str[] = {"60 Hz", "50 Hz"};
	char value[128];	
	int idx = 0;

	memset(value, 0x00, sizeof(value));	
	_get_sysdb_value(fp, "sys.info.sig_type", value);

	idx = atoi(value);
	g_sprintf(str, "AC POWER FREQUENCY = [ %s ]\n", freq_str[idx]);
	return 0;
}

static int _get_language_string(FILE *fp, char *str)
{
	char value[128];		

	memset(value, 0x00, sizeof(value));	
	_get_sysdb_value(fp, "disp.osd.lang", value);

	g_sprintf(str, "LANGUAGE = [ %s ]\n", value);
	return 0;
}

static int _get_camera_color_string(FILE *fp, char *str)
{
	char value[128];		
	int brightness = 0, contrast = 0, tint = 0, color = 0, sharpness = 0;

	memset(value, 0x00, sizeof(value));	
	_get_sysdb_value(fp, "cam.C0.bright", value);
	brightness = atoi(value);

	memset(value, 0x00, sizeof(value));	
	_get_sysdb_value(fp, "cam.C0.contrast", value);
	contrast = atoi(value);

	memset(value, 0x00, sizeof(value));	
	_get_sysdb_value(fp, "cam.C0.tint", value);
	tint = atoi(value);

	memset(value, 0x00, sizeof(value));	
	_get_sysdb_value(fp, "cam.C0.color", value);
	color = atoi(value);

	memset(value, 0x00, sizeof(value));	
	_get_sysdb_value(fp, "cam.C0.sharpness", value);
	sharpness = atoi(value);

	g_sprintf(str, "CAMERA COLOR = [ BRIGHTNESS:%d, CONTRAST:%d, TINT:%d, COLOR:%d, SHARPNESS:%d ]\n", brightness, contrast, tint, color, sharpness);
	return 0;
}

static int _get_init_wizard_string(FILE *fp, char *str)
{
	const char *onoff_str[] = {"OFF", "ON"};
	char value[128];
	int idx = 0;

	memset(value, 0x00, sizeof(value));

	_get_sysdb_value(fp, "sys.init.func", value);

	idx = atoi(value);
	g_sprintf(str, "INIT WIZARD = [ %s ]\n", onoff_str[idx]);
	return 0;
}

static int _get_model_name_string(FILE *fp, char *str)
{
	char value[128];

	memset(value, 0x00, sizeof(value));

	_get_sysdb_value(fp, "sys.info.model", value);

	g_sprintf(str, "MODEL NAME = [ %s ]\n", value);
	return 0;
}

static int _get_contents_tmpenv(char *contents)
{
	FILE *env_fp;
	char tmp[128];

	env_fp = fopen("tmp.env", "r+");
	
	if (env_fp == NULL)	{
		printf("not found tmp.env file\n");
		return -1;
	}

	memset(tmp, 0x00, sizeof(tmp));

	_get_bootlogo_path_string(env_fp, tmp);
	strcat(contents, tmp);

	_get_timelinelogo_path_string(env_fp, tmp);
	strcat(contents, tmp);

	_get_png_path_string(env_fp, tmp);
	strcat(contents, tmp);

	_get_res_path_string(env_fp, tmp);
	strcat(contents, tmp);

	_get_colorcfg_path_string(env_fp, tmp);
	strcat(contents, tmp);

	fclose(env_fp);

	return 0;
}

static int _get_contents_sysdb(char *contents)
{
	FILE *db_fp;
	char tmp[128];

	db_fp = fopen("../nf_sysdb.conf", "r+");
	
	if (db_fp == NULL)	{
		printf("not found nf_sysdb.conf file\n");
		return -1;
	}

	memset(tmp, 0x00, sizeof(tmp));

	_get_dhcp_string(db_fp, tmp);
	strcat(contents, tmp);

	_get_date_format_string(db_fp, tmp);
	strcat(contents, tmp);

	_get_time_format_string(db_fp, tmp);	
	strcat(contents, tmp);

	_get_timezone_string(db_fp, tmp);
	strcat(contents, tmp);

	_get_dst_string(db_fp, tmp);
	strcat(contents, tmp);

	_get_ac_power_freq_string(db_fp, tmp);
	strcat(contents, tmp);

	_get_language_string(db_fp, tmp);
	strcat(contents, tmp);

	_get_camera_color_string(db_fp, tmp);
	strcat(contents, tmp);

	_get_init_wizard_string(db_fp, tmp);
	strcat(contents, tmp);

	_get_model_name_string(db_fp, tmp);
	strcat(contents, tmp);

	fclose(db_fp);

	return 0;
}

static int _get_info_filename(char *filename)
{
	FILE *env_fp;
	char model[32];
	char channel[32];
	char vendor[32];	

	memset(model, 0x00, sizeof(model));
	memset(channel, 0x00, sizeof(channel));
	memset(vendor, 0x00, sizeof(vendor));

	env_fp = fopen("tmp.env", "r+");
	
	if (env_fp == NULL)	{
		printf("not found tmp.env file\n");
		return -1;
	}

	_get_oem_string(env_fp, model, channel, vendor);
	sprintf(filename, "%s_%s_%s", model, channel, vendor);

	fclose(env_fp);

	return 0;
}

static int _write_contents_info(char *filename, char *contents)
{
	FILE *info_fp;
	char path[256];

	memset(path, 0x00, sizeof(path));

	sprintf(path, "./info/%s.info", filename);

	if (access(path, F_OK) == 0) {
		strcat(path, ".diff");
	}

	info_fp = fopen(path, "w");

	if (info_fp == NULL) {
		printf("not found info file\n");
		return -1;
	}	

	fprintf(info_fp, "%s\n", contents);

	fclose(info_fp);

	return 0;
}

static int _diff_oem_info(char *filename)
{
	FILE *rlt_fp;
	char pre_infofile[128];
	char post_infofile[128];
	char resultfile[128];

	FILE *pre_fp, *post_fp;
	char pre_contents[2048];
	char post_contents[2048];

	memset(pre_infofile, 0x00, sizeof(pre_infofile));
	memset(post_infofile, 0x00, sizeof(post_infofile));
	memset(resultfile, 0x00, sizeof(resultfile));

	memset(pre_contents, 0x00, sizeof(pre_contents));
	memset(post_contents, 0x00, sizeof(post_contents));

	sprintf(pre_infofile, "./info/%s.info", filename);
	sprintf(post_infofile, "./info/%s.info.diff", filename);
	sprintf(resultfile, "./result/%s.log", filename);

	if (access(resultfile, F_OK) != -1) {
		remove(resultfile);
	}

	pre_fp = fopen(pre_infofile, "r+");
	
	if (pre_fp)
	{
		fread(pre_contents, 1, 2048, pre_fp);
		fclose(pre_fp);
	}

	post_fp = fopen(post_infofile, "r+");
	
	if (post_fp)
	{
		fread(post_contents, 1, 2048, post_fp);
		fclose(post_fp);
	}

	g_message("%s, %d, pre_contents:\n%s", __FUNCTION__, __LINE__, pre_contents);
	g_message("%s, %d, post_contents:\n%s", __FUNCTION__, __LINE__, post_contents);

	if (strcmp(pre_contents, post_contents) == 0) return 1;

	rlt_fp = fopen(resultfile, "w");

	fprintf(rlt_fp, "#!/bin/sh\n\n");
	fprintf(rlt_fp, "cp -aR ./info/%s.* ./tmp/\n", filename);

	fclose(rlt_fp);

	return 0;
}


int main(int argc, char *argv[])
{
	char filename[128];
	char contents[2048];
	int ret = 0;

	memset(filename, 0x00, sizeof(filename));		
	memset(contents, 0x00, sizeof(contents));	

	_get_contents_tmpenv(contents);
	_get_contents_sysdb(contents);
	_get_info_filename(filename);
	_write_contents_info(filename, contents);
	_diff_oem_info(filename);

    return ret;
}


