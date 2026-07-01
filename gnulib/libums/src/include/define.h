#ifndef define_h
#define define_h

#define VERSION				"1.0"

#define EXT_FLAG_SIZE		2
#define EXT_MSGID_SIZE		64
#define EXT_PPID_SIZE		32
#define EXT_PHONE_SIZE		24
#define EXT_NAME_SIZE		32
#define EXT_STAMP_SIZE		10
#define EXT_UINFO_SIZE		32
#define EXT_MSG_BODY_SIZE	2048
#define EXT_WAP_URL_SIZE	80
#define EXT_TEMPLATE_SIZE	32

#define EXT_SIZE_2			2
#define EXT_SIZE_5			5
#define EXT_SIZE_10			10
#define EXT_SIZE_20			20
#define EXT_SIZE_64			64
#define EXT_SIZE_128		128
#define EXT_SIZE_256		256
#define EXT_SIZE_1024		1024
#define EXT_SIZE_2048		2048
#define EXT_MAX_SIZE		5096

typedef struct uds_msg
{
	char cmid[EXT_MSGID_SIZE+1];
	char umid[EXT_PPID_SIZE+1];
	char msg_type[EXT_SIZE_20+1];
	char send_time[EXT_STAMP_SIZE+1];
	char report_time[EXT_STAMP_SIZE+1];
	char dest_phone[EXT_PHONE_SIZE+1];
	char dest_name[EXT_NAME_SIZE+1];
	char send_phone[EXT_PHONE_SIZE+1];
	char send_name[EXT_NAME_SIZE+1];
	char subject[EXT_SIZE_128+1];
	char msg_body[EXT_MSG_BODY_SIZE+1];
	char wap_url[EXT_WAP_URL_SIZE+1];
	char cover_flag[EXT_FLAG_SIZE];
	char sms_flag[EXT_FLAG_SIZE];
	char reply_flag[EXT_FLAG_SIZE];
	char retry_cnt[EXT_FLAG_SIZE];
	char fax_file[EXT_SIZE_256+1];
	char attach_file[EXT_SIZE_256+1];
	char vxml_file[EXT_SIZE_64+1];
	char cinfo[EXT_TEMPLATE_SIZE+1];
} msg_t;

typedef struct uds_rep
{
	char device[EXT_SIZE_20];
	char delivery_time[EXT_STAMP_SIZE+1];

	char cmid[EXT_MSGID_SIZE+1];
	char umid[EXT_PPID_SIZE+1];
	char dest_phone[EXT_PHONE_SIZE+1];
	char dest_name[EXT_NAME_SIZE+1];
	char report_time[EXT_STAMP_SIZE+1];
	char call_status[EXT_SIZE_10];
	char use_page[EXT_SIZE_10];
	char use_time[EXT_SIZE_10];
	char sn_result[EXT_SIZE_10];
	char wap_info[EXT_SIZE_5];
	char cinfo[EXT_TEMPLATE_SIZE+1];
} rep_t;

#endif
