#include "webra_fcgi.h"

#define MAX_DISKS 16

#if 0
WEBSVR_FIELD websvr_set_disk_management[] =
{
  {"record_timelimit", 		WEBSVR_CHK_POST, WEBSVR_CHK_UINT, 	WEBSVR_CHK_OPTIONAL, 	0, 2592000, 0, WEBSVR_CHK_BOOLEAN, 	NULL, {0,} ,   0},
  {NULL,}
};

gint _websvr_set_disk_management_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_DISK_MANAGEMENT diskman;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_DISK_MANAGEMENT, sizeof(WEBSVR_DISK_MANAGEMENT) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&diskman, 0, sizeof(WEBSVR_DISK_MANAGEMENT));

  diskman.record_timelimit = websvr_get_int(field, "record_timelimit");

  memcpy(packet->data, &diskman, sizeof(WEBSVR_DISK_MANAGEMENT));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_disk_management_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_DISK_MANAGEMENT diskman;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&diskman, 0, sizeof(WEBSVR_DISK_MANAGEMENT) );
  memcpy(&diskman, packet->data, sizeof(WEBSVR_DISK_MANAGEMENT) );

  websvr_print_field("diskman", -1, "%d", diskman.record_timelimit);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_disk_management_proc = {
  .field								=	websvr_set_disk_management,
  .func_make							=	_websvr_set_disk_management_make_proc,
  .func_output						=  	_websvr_set_disk_management_output_proc,
  .func_send							= 	NULL,
  .func_receive						=  	NULL,
};
#endif
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_storage_disk_information[] =
{
  {NULL,}
};

gint _websvr_get_storage_disk_information_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_STORAGE_DISKINFO, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_storage_disk_information_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_DISK_INFO di;
  int i;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&di, 0, sizeof(WEBSVR_DISK_INFO) );
  memcpy(&di, packet->data, sizeof(WEBSVR_DISK_INFO) );

  websvr_print_field("disk_count", -1, "%d", di.disk_count);
  websvr_print_field("tsize", -1, "%d", di.total.tsize);
  websvr_print_field("tstart", -1, "%s", di.total.trec_start);
  websvr_print_field("tend", -1, "%s", di.total.trec_end);


  // INTERNAL
  websvr_print_field("in_count", -1, "%d", di.grp_count[0]);
  websvr_print_field("in_tsize", -1, "%d", di.grp_total[0].tsize);
  websvr_print_field("in_tstart", -1, "%s", di.grp_total[0].trec_start);
  websvr_print_field("in_tend", -1, "%s", di.grp_total[0].trec_end);

  for( i=0 ; i < MAX_DISKS ; i++ ) {
    websvr_print_field("in_id%d", i, "%d", di.unit[0][i].id);

    websvr_print_field("in_model%d", i, "%s", di.unit[0][i].model);
    websvr_print_field("in_exist%d", i, "%d", di.unit[0][i].exist);
    websvr_print_field("in_sysdisk%d", i, "%d", di.unit[0][i].sys_disk);
    websvr_print_field("in_state%d", i, "%d", di.unit[0][i].state);
    websvr_print_field("in_size%d", i, "%llu", di.unit[0][i].size);
    websvr_print_field("in_use%d", i, "%d", di.unit[0][i].use);
    websvr_print_field("in_serial%d", i, "%s", di.unit[0][i].serial);

    websvr_print_field("in_mintm%d", i, "%s", di.time[0][i].min_time);
    websvr_print_field("in_maxtm%d", i, "%s", di.time[0][i].max_time);

    websvr_print_field("in_smart%d", i, "%d", di.status[0][i]);
  }

  // EXTERNAL
  websvr_print_field("ex_count", -1, "%d", di.grp_count[1]);
  websvr_print_field("ex_tsize", -1, "%d", di.grp_total[1].tsize);
  websvr_print_field("ex_tstart", -1, "%s", di.grp_total[1].trec_start);
  websvr_print_field("ex_tend", -1, "%s", di.grp_total[1].trec_end);

  for( i=0 ; i < MAX_DISKS ; i++ ) {
    websvr_print_field("ex_id%d", i, "%d", di.unit[1][i].id);

    websvr_print_field("ex_model%d", i, "%s", di.unit[1][i].model);
    websvr_print_field("ex_exist%d", i, "%d", di.unit[1][i].exist);
    websvr_print_field("ex_sysdisk%d", i, "%d", di.unit[1][i].sys_disk);
    websvr_print_field("ex_state%d", i, "%d", di.unit[1][i].state);
    websvr_print_field("ex_size%d", i, "%llu", di.unit[1][i].size);
    websvr_print_field("ex_use%d", i, "%d", di.unit[1][i].use);
    websvr_print_field("ex_serial%d", i, "%s", di.unit[1][i].serial);

    websvr_print_field("ex_mintm%d", i, "%s", di.time[1][i].min_time);
    websvr_print_field("ex_maxtm%d", i, "%s", di.time[1][i].max_time);

    websvr_print_field("ex_smart%d", i, "%d", di.status[1][i]);
  }
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_storage_disk_information_proc = {
  .field          = websvr_get_storage_disk_information,
  .func_make      = _websvr_get_storage_disk_information_make_proc,
  .func_output    = _websvr_get_storage_disk_information_output_proc,
  .func_send      = NULL,
  .func_receive   = NULL,
};

///////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_storage_disk_operation[] =
{
  {NULL,}
};

gint _websvr_get_storage_disk_operation_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_STORAGE_DISKOP, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_storage_disk_operation_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_DISK_OP diskop;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&diskop, 0, sizeof(WEBSVR_DISK_OP) );
  memcpy(&diskop, packet->data, sizeof(WEBSVR_DISK_OP) );

  websvr_print_field("overwrite", -1, "%d", diskop.overWrite);
  websvr_print_field("timelimit", -1, "%d", diskop.timeLimit);
  websvr_print_field("timelimit_type", -1, "%d", diskop.timeLimit_type);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_storage_disk_operation_proc = {
  .field          = websvr_get_storage_disk_operation,
  .func_make      = _websvr_get_storage_disk_operation_make_proc,
  .func_output    = _websvr_get_storage_disk_operation_output_proc,
  .func_send      = NULL,
  .func_receive   = NULL,
};


///////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_set_storage_disk_operation[] =
{
  {"overwrite",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {"timelimit",     WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, 20000000, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
  {"timelimit_type",WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,  0, 3, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#if WEB_MODEL_TYPE != UTM2G
  {"systemRestart", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_N_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
#endif
  {NULL,}
};

gint _websvr_set_storage_disk_operation_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_DISK_OP diskOp;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_STORAGE_DISKOP, sizeof(WEBSVR_DISK_OP) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  diskOp.overWrite = websvr_get_int(field, "overwrite");
  diskOp.timeLimit = websvr_get_int(field, "timelimit");
  diskOp.timeLimit_type = websvr_get_int(field, "timelimit_type");
#if WEB_MODEL_TYPE != UTM2G
  diskOp.systemRestart = websvr_get_int(field, "systemRestart");
#endif
  memcpy(packet->data, &diskOp, sizeof(WEBSVR_DISK_OP));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_storage_disk_operation_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_DISK_OP diskOp;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy(&diskOp, packet->data, sizeof(WEBSVR_DISK_OP) );

  websvr_print_field("overwrite", -1, "%d", diskOp.overWrite);
  websvr_print_field("timelimit", -1, "%d", diskOp.timeLimit);
  websvr_print_field("timelimit_type", -1, "%d", diskOp.timeLimit_type);
#if WEB_MODEL_TYPE != UTM2G
  websvr_print_field("systemRestart", -1, "%d", diskOp.systemRestart);
#endif
  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_storage_disk_operation_proc = {
  .field          = websvr_set_storage_disk_operation,
  .func_make      = _websvr_set_storage_disk_operation_make_proc,
  .func_output    = _websvr_set_storage_disk_operation_output_proc,
  .func_send      = NULL,
  .func_receive   = NULL,
};

///////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_storage_smart[] =
{
  {NULL,}
};

gint _websvr_get_storage_smart_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_STORAGE_SMART, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_storage_smart_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_DISK_SMART       smart;
  WEBSVR_SMART_STATUS     *st;

  int i;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&smart, 0, sizeof(WEBSVR_DISK_SMART) );
  memcpy(&smart, packet->data, sizeof(WEBSVR_DISK_SMART) );

  websvr_print_field("chkInterval", -1, "%d", smart.chkInterval);
  websvr_print_field("diskCnt", -1, "%d", smart.diskCnt);

  if( smart.diskCnt <= 0 ) {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  // INTERNAL
  st = smart.status[0];
  for ( i=0; i < 16 ; i++ ) {
    websvr_print_field("in_status%d", i, "%d", st[i].disk_status);
    websvr_print_field("in_temperature%d", i, "%d", st[i].temperature_celsius);
    websvr_print_field("in_readerr%d", i, "%d", st[i].raw_read_error_rate.value);
    websvr_print_field("in_seekerr%d", i, "%d", st[i].seek_error_rate.value);
    websvr_print_field("in_realloc%d", i, "%llu", st[i].reallocated_sector_ct.raw);
    websvr_print_field("in_spinup%d", i, "%llu", st[i].spin_up_time.raw);
    websvr_print_field("in_spinretry%d", i, "%d", st[i].spin_retry_cnt);
    websvr_print_field("in_startstop%d", i, "%d", st[i].start_stop_cnt);
    websvr_print_field("in_powercyc%d", i, "%d", st[i].power_cycle_cnt);
    websvr_print_field("in_diskonhours%d", i, "%d", st[i].power_on_hours);
    websvr_print_field("in_serial%d", i, "%s", st[i].sSerialNo);
  }

  websvr_print_field("in_readerr_th", -1, "%d", st[0].raw_read_error_rate.threshold);
  websvr_print_field("in_seekerr_th", -1, "%d", st[0].seek_error_rate.threshold);
  websvr_print_field("in_realloc_th", -1, "%d", 100);

  // EXTERNAL
  st = smart.status[1];
  for ( i=0; i < 16 ; i++ ) {
    websvr_print_field("ex_status%d", i, "%d", st[i].disk_status);
    websvr_print_field("ex_temperature%d", i, "%d", st[i].temperature_celsius);
    websvr_print_field("ex_readerr%d", i, "%d", st[i].raw_read_error_rate.value);
    websvr_print_field("ex_seekerr%d", i, "%d", st[i].seek_error_rate.value);
    websvr_print_field("ex_realloc%d", i, "%llu", st[i].reallocated_sector_ct.raw);
    websvr_print_field("ex_spinup%d", i, "%llu", st[i].spin_up_time.raw);
    websvr_print_field("ex_spinretry%d", i, "%d", st[i].spin_retry_cnt);
    websvr_print_field("ex_startstop%d", i, "%d", st[i].start_stop_cnt);
    websvr_print_field("ex_powercyc%d", i, "%d", st[i].power_cycle_cnt);
    websvr_print_field("ex_diskonhours%d", i, "%d", st[i].power_on_hours);
    websvr_print_field("ex_serial%d", i, "%s", st[i].sSerialNo);
  }

  websvr_print_field("ex_readerr_th", -1, "%d", st[0].raw_read_error_rate.threshold);
  websvr_print_field("ex_seekerr_th", -1, "%d", st[0].seek_error_rate.threshold);
  websvr_print_field("ex_realloc_th", -1, "%d", 100);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_storage_smart_proc = {
  .field          = websvr_get_storage_smart,
  .func_make      = _websvr_get_storage_smart_make_proc,
  .func_output    = _websvr_get_storage_smart_output_proc,
  .func_send      = NULL,
  .func_receive   = NULL,
};

/*-----------------------------------------------------------------------------
 *  HTTP API 1.4
 *  Disk Info
 *  Retrieve disk(s) information.
 *  api : get_setup.disk.info
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_get_disk_info[] =
{
  {NULL,}
};

gint _websvr_get_disk_info_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  if (websvr_make_header(packet, WEBSVR_FIELD_GET_DISK_INFO, 0 ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_disk_info_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_DISK_INFO_API disk_info;
  int i;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&disk_info, 0, sizeof(WEBSVR_DISK_INFO_API) );
  memcpy(&disk_info, packet->data, sizeof(WEBSVR_DISK_INFO_API) );

  websvr_print_field("start_time", -1, "%d", disk_info.start_time);
  websvr_print_field("end_time", -1, "%d", disk_info.end_time);
  websvr_print_field("disk_write_mode", -1, "%d", disk_info.disk_write_mode);
  websvr_print_field("disk_rtl_time", -1, "%d", disk_info.disk_rtl_time);
  websvr_print_field("total_capacity", -1, "%d", disk_info.total_capacity);
  websvr_print_field("used_capacity", -1, "%d", disk_info.used_capacity);

  websvr_print_field("in_disk_count", -1, "%d", disk_info.in_disk_count);
  for (i = 0 ; i < disk_info.in_disk_count; i++)
  {
    websvr_print_field("in_start_time%d", i, "%d", disk_info.disks[0][i].start_time);
    websvr_print_field("in_end_time%d", i, "%d", disk_info.disks[0][i].end_time);
    websvr_print_field("in_model%d", i, "%s", disk_info.disks[0][i].model);
    websvr_print_field("in_capacity%d", i, "%d", disk_info.disks[0][i].capacity);
    websvr_print_field("in_is_sysdisk%d", i, "%d", disk_info.disks[0][i].is_sysdisk);
  }

  websvr_print_field("ex_disk_count", -1, "%d", disk_info.ex_disk_count);
  for (i = 0 ; i < disk_info.ex_disk_count; i++)
  {
    websvr_print_field("ex_start_time%d", i, "%d", disk_info.disks[1][i].start_time);
    websvr_print_field("ex_end_time%d", i, "%d", disk_info.disks[1][i].end_time);
    websvr_print_field("ex_model%d", i, "%s", disk_info.disks[1][i].model);
    websvr_print_field("ex_capacity%d", i, "%d", disk_info.disks[1][i].capacity);
    websvr_print_field("ex_is_sysdisk%d", i, "%d", disk_info.disks[1][i].is_sysdisk);
  }

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_disk_info_proc = {
  .field          = websvr_get_disk_info,
  .func_make      = _websvr_get_disk_info_make_proc,
  .func_output    = _websvr_get_disk_info_output_proc,
  .func_send      = NULL,
  .func_receive   = NULL,
};

/*-----------------------------------------------------------------------------
 *  HTTP API 1.4
 *  Retrieve disk(s) S.M.A.R.T information.
 *  api : get_setup.disk.smart
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_get_disk_smart[] =
{
    {"group", WEBSVR_CHK_POST, WEBSVR_CHK_BOOL, WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"index", WEBSVR_CHK_POST, WEBSVR_CHK_BOOL, WEBSVR_CHK_OPTIONAL,  0, 9, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {NULL,}
};

gint _websvr_get_disk_smart_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_DISK_SMART_API smart = {0, };

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_DISK_SMART, sizeof(WEBSVR_DISK_SMART_API) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&smart, 0, sizeof(WEBSVR_DISK_SMART_API));

  smart.group = websvr_get_int(field, "group");
  smart.index = websvr_get_int(field, "index");

  memcpy(packet->data, &smart, sizeof(WEBSVR_DISK_SMART_API));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_disk_smart_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_DISK_SMART_API smart;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&smart, 0, sizeof(WEBSVR_DISK_SMART_API) );
  memcpy(&smart, packet->data, sizeof(WEBSVR_DISK_SMART_API) );

  websvr_print_field("status", -1, "%d", smart.status);
  websvr_print_field("temperature", -1, "%d", smart.temperature);
  websvr_print_field("readerr", -1, "%d", smart.readerr);
  websvr_print_field("seekerr", -1, "%d", smart.seekerr);
  websvr_print_field("reallocbadsector", -1, "%d", smart.reallocbadsector);
  websvr_print_field("spinup", -1, "%d", smart.spinup);
  websvr_print_field("spinretry", -1, "%d", smart.spinretry);
  websvr_print_field("startstop", -1, "%d", smart.startstop);
  websvr_print_field("powercyc", -1, "%d", smart.powercyc);
  websvr_print_field("diskonhours", -1, "%d", smart.diskonhours);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_disk_smart_proc = {
  .field          = websvr_get_disk_smart,
  .func_make      = _websvr_get_disk_smart_make_proc,
  .func_output    = _websvr_get_disk_smart_output_proc,
  .func_send      = NULL,
  .func_receive   = NULL,
};

/*-----------------------------------------------------------------------------
 *  HTTP API 1.4
 *  Disk S.M.A.R.T (Raw data)
 *  Retrieve disk(s) S.M.A.R.T raw data.
 *  api : get_setup.disk.smart_raw
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_get_disk_smart_raw[] =
{
    {"group", WEBSVR_CHK_POST, WEBSVR_CHK_BOOL, WEBSVR_CHK_OPTIONAL,  0, 1, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {"index", WEBSVR_CHK_POST, WEBSVR_CHK_BOOL, WEBSVR_CHK_OPTIONAL,  0, 9, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {NULL,}
};

gint _websvr_get_disk_smart_raw_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_DISK_SMART_RAW_API smart_raw;

  if (websvr_make_header(packet, WEBSVR_FIELD_GET_DISK_SMART_RAW, sizeof(WEBSVR_DISK_SMART_RAW_API) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memset(&smart_raw, 0, sizeof(WEBSVR_DISK_SMART_RAW_API));

  smart_raw.group = websvr_get_int(field, "group");
  smart_raw.index = websvr_get_int(field, "index");

  memcpy(packet->data, &smart_raw, sizeof(WEBSVR_DISK_SMART_RAW_API));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_disk_smart_raw_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_DISK_SMART_RAW_API smart_raw;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy(&smart_raw, packet->data, sizeof(WEBSVR_DISK_SMART_RAW_API) );

  //data_size = packet->header.dlen;
  websvr_print_handler(smart_raw.raw_text);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_disk_smart_raw_proc = {
  .field          = websvr_get_disk_smart_raw,
  .func_make      = _websvr_get_disk_smart_raw_make_proc,
  .func_output    = _websvr_get_disk_smart_raw_output_proc,
  .func_send      = NULL,
  .func_receive   = NULL,
};

/*-----------------------------------------------------------------------------
 *  Storage Page's Button handlers
 *-----------------------------------------------------------------------------*/
WEBSVR_FIELD websvr_set_storage_btn[] =
{
    {"btn", WEBSVR_CHK_POST, WEBSVR_CHK_UINT, WEBSVR_CHK_OPTIONAL,  0, WEBSVR_DISK_BTN_NR, 0, WEBSVR_CHK_BOOLEAN, NULL, {0,}, 0},
    {NULL,}
};

gint _websvr_set_storage_btn_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_DISK_BTN btn;

  if (websvr_make_header(packet, WEBSVR_FIELD_SET_STORAGE_BUTTON_CMD, sizeof(WEBSVR_DISK_BTN) ) != WEBSVR_ERR_RET_SUCCESS )
  {
    return WEBSVR_ERR_RET_INTERNAL;
  }

  btn.btn = websvr_get_int(field, "btn");
  btn.ret = 0;

  memcpy(packet->data, &btn, sizeof(WEBSVR_DISK_BTN));

  return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_set_storage_btn_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
  WEBSVR_DISK_BTN btn;

  if (packet->data == NULL)
  {
    websvr_err_handler("%s input data error", __FUNCTION__);
    return WEBSVR_ERR_RET_INTERNAL;
  }

  memcpy(&btn, packet->data, sizeof(WEBSVR_DISK_BTN) );

  websvr_print_field("btn", -1, "%d", btn.btn);
  websvr_print_field("ret", -1, "%d", btn.ret);

  return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_set_storage_btn_proc = {
  .field          = websvr_set_storage_btn,
  .func_make      = _websvr_set_storage_btn_make_proc,
  .func_output    = _websvr_set_storage_btn_output_proc,
  .func_send      = NULL,
  .func_receive   = NULL,
};
