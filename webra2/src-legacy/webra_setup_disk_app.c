#include "webra_fcgi.h"

///////////////////////////////////////////////////////////////////////////////

/*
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
*/
////////////////////////////////////////////////////////////////////////////////
WEBSVR_FIELD websvr_get_disk_management[] =
{
	{NULL,}
};

gint _websvr_get_disk_management_make_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	if (websvr_make_header(packet, WEBSVR_FIELD_GET_DISK_MANAGEMENT, 0 ) != WEBSVR_ERR_RET_SUCCESS )
	{
		return WEBSVR_ERR_RET_INTERNAL;
	}

	return WEBSVR_ERR_RET_SUCCESS;
}

gint _websvr_get_disk_management_output_proc(WEBSVR_INFO *info, WEBSVR_FIELD *field, WEBSVR_PACKET *packet)
{
	WEBSVR_DISK_MANAGEMENT diskman;
	
	if (packet->data == NULL)
	{
		websvr_err_handler("%s input data error", __FUNCTION__);
		return WEBSVR_ERR_RET_INTERNAL;
	}
	
	memset(&diskman, 0, sizeof(WEBSVR_DISK_MANAGEMENT) );
	memcpy(&diskman, packet->data, sizeof(WEBSVR_DISK_MANAGEMENT) );
	
	websvr_print_field("record_timelimit", -1, "%d", diskman.record_timelimit);
	
	return WEBSVR_ERR_RET_SUCCESS;
}

WEBSVR_PROC websvr_get_disk_management_proc = {
	.field								=	websvr_get_disk_management,
	.func_make							=	_websvr_get_disk_management_make_proc,
	.func_output						=  	_websvr_get_disk_management_output_proc,
	.func_send							= 	NULL,
	.func_receive						=  	NULL,
};
