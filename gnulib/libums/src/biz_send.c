#include "biz_send.h"
#include "daou_aes.h"

extern unsigned char encrypt_key[];// = {0x24 ,0x31,0x31,0x62,0x69,0x7A,0x73,0x65,0x72,0x76,0x65,0x72,0x31,0x33,0x26,0x3F,0x00};


extern unsigned char encrypt_iv[];//= {0x26,0x38,0x33,0x63,0x6C,0x69,0x65,0x6E,0x74,0x62,0x69,0x7A,0x31,0x33,0x24,0x21,0x00};


int sendBegin(char* ip, char* port, char* id, char* pw, int *ret)
{


	return fnConnectGW(ip, port, id, pw, ret);
}

int sendEnd(int nSockFd)
{
	fnSocketClose(nSockFd);
	return 1;
}

int sendPing(int nSockFd)
{
	return fnSendPing(nSockFd);
}

int sendMsg(int nSockFd, msg_t *_msg, int encrypt)
{
	int nRet = 1;

	char szSmsBody[EXT_SIZE_256] = {0,};
	char msg[EXT_SIZE_128] = {0,};
	char str[131072];
	char destphone[EXT_SIZE_128]= {0,};

	if (strlen(_msg->cmid) < 1) {
		QrioLog("[ERROR] Wrong ID, CMID=%s\n", _msg->cmid);
		return -1;
	}

	if (strstr(_msg->msg_type, "sms")) {
		if (strncmp(_msg->dest_phone, "002", 3) != 0) {
			if (strlen(_msg->msg_body) > 85) {
				_msg->msg_body[85] = '\0';
			}
		}
	} else if (strstr(_msg->msg_type, "wap")) {
		if (strlen(_msg->wap_url) > 80) {
			QrioLog("[ERROR] URL Size is Over, URL_SIZE=%d, LIMIT_URL_SIZE=80\n", strlen(_msg->wap_url));
			return -1;
		}

		if (strlen(_msg->wap_url) + strlen(_msg->msg_body) > 85) {
			_msg->msg_body[85 - strlen(_msg->wap_url)] = '\0';
		}
	} else if (strstr(_msg->msg_type, "mms")) {
		nRet = fnIsValidMmsSize(FILE_PATH, _msg->attach_file);
		if (nRet < 0) {
			return -1;
		}

		nRet = fnMakeMmsTxt(FILE_PATH, _msg->cmid, _msg->msg_body, _msg->attach_file);
		if (nRet < 0) {
			return -1;
		}
		replace_str(_msg->fax_file, _msg->attach_file, "|", "\n");

	}

	memset(destphone, 0x00, sizeof(destphone));
	memset(msg, 0x00, sizeof(msg));

	if (strlen(_msg->dest_phone) < 7)    QrioLog("[INFO] Wrong Phone Number, DEST_PHONE=%s\n", _msg->dest_phone);
	if (strlen(_msg->dest_name) < 1)    sprintf(_msg->dest_name, "noname");

	if(encrypt) {
        NonSpace(_msg->dest_phone);

		if(DaouEncrypt(_msg->dest_phone, destphone, encrypt_key)==-1){
				QrioLog("[ERROR]Can't Encrypt DEST_PHONE, dest_phone = %s\n", _msg->dest_phone);
				return -3;
		}
	}else {
		strcpy(destphone,_msg->dest_phone);
	}

	NonSpace(_msg->msg_body);
	memset(szSmsBody, 0x00, sizeof(szSmsBody));
	if (strchr(_msg->msg_body, '\n'))
		sprintf(szSmsBody, "<<__START__\n%s__END__>>", _msg->msg_body);
	else
		strcpy(szSmsBody, _msg->msg_body);

	if(encrypt) {
			NonSpace(szSmsBody);
			if(DaouEncrypt(szSmsBody, msg, encrypt_key)==-1){
					QrioLog("[ERROR]Can't Encrypt MSG_BODY, msg_body = %s\n",  szSmsBody);
					return -3;
			}
			NonSpace(msg);
	}else {
		strcpy(msg, _msg->msg_body);
	}
	QrioLog("destphone %s msg %s\n",destphone,msg);
	memset(str, 0x00, sizeof(str));
	sprintf(str, "VERSION:=1.0\n"
			"DEVICE:=%s\n"
			"CMSGID:=%s\n"
			"PHONE:=%s\n"
			//"TO_NAME:=%s\n"
			//"SUBJECT:=%s\n"
			"UNIXTIME:=%s\n"
			"CALLBACK:=%s\n"
			"MSG:=%s\n",
			//"USERDATA:=%s\n"
			//"SENDER_NAME:=%s\n"
			//"COVER_FLAG:=%s\n"
			//"FAX_FILE:=%s\n"
			//"ATTACH_FILE:=%s\n"
			//"TEMPLATE_FILE:=%s\n"
			//"WAP_URL:=%s\n"
			//"RETRYCNT:=%s\n"
			//"SMS_FLAG:=%s\n"
			//"REPLY_FLAG:=%s\n",
			_msg->msg_type, _msg->cmid, destphone,
			// _msg->dest_name, _msg->subject,
			_msg->send_time, _msg->send_phone, msg
			// _msg->cinfo,
			//_msg->send_name, _msg->cover_flag, szFaxFile, _msg->attach_file, _msg->vxml_file,
			//_msg->wap_url, _msg->retry_cnt, _msg->sms_flag, _msg->reply_flag);
			);
	QrioLog("str %s\n",str);

	/* S. Send */
	nRet = fnBizSend(nSockFd, str, _msg->cmid, FILE_PATH);
	if (nRet < 0) {
		return -1;
	}
	return 1;
}

int fnIsBlacklist(char *szTarget)
{
	char szBlackFile[EXT_SIZE_256];

	memset(szBlackFile, 0x00, sizeof(szBlackFile));
	sprintf(szBlackFile, "%s/%s", BLK_PATH, szTarget);

	if (!access(szBlackFile, F_OK)) {
		QrioLog("[ERROR] Denied Phone Number, DEST_PHONE=%s\n", szTarget);
		return -1;
	}

	return 1;
}

int fnIsValidMmsSize(char *szDirPath, char *szAttachFiles)
{
	char szFileName[EXT_SIZE_128];
	char szFileExt[EXT_SIZE_128];
	char szFilePath[EXT_SIZE_128];
	char *pp1, *pp2;
	char szTmp[EXT_SIZE_128];

	int nFileSize = 0;
	int nMmsTxtSize = 0;
	int nMmsImgSize = 0;

	if (strlen(szAttachFiles) > 3) {
		if (szAttachFiles[strlen(szAttachFiles)-1] != '|')
			strcat(szAttachFiles, "|");
	}

	memset(szTmp, 0x00, sizeof(szTmp));
	strcpy(szTmp, szAttachFiles);
	pp1 = szTmp;
	while (pp2 = strstr(pp1, "|")) {
		*pp2 = '\0' ;

		memset(szFileName, 0x00, sizeof(szFileName));
		strcpy(szFileName, pp1);
		if (!strcmp(szFileName, "")) {
			QrioLog("Not Capable the File, FILE=%s\n", szFileName);
			return -1;
		}

		memset(szFilePath, 0x00, sizeof(szFilePath));
		sprintf(szFilePath, "%s/%s", szDirPath, szFileName);

		/* 이전에 전송한 파일의 가능성 */
		if (access(szFilePath, R_OK) != 0) {
			return 1;
		}

		nFileSize = get_filesize(szFilePath);
		if (nFileSize == 0) {
			QrioLog("[ERROR] Not Capable the File Size, FILE=%s, FILE_SIZE=%d\n", szFileName, nFileSize);
			return -1;
		}

		memset(szFileExt, 0x00, sizeof(szFileExt));
		get_upper_file_ext(szFileExt, szFileName);

		if (!strcmp(szFileExt, "TXT")) {
			nMmsTxtSize += nFileSize;
		} else if (!strcmp(szFileExt, "JPG")) {
			nMmsImgSize += nFileSize;
		} else if (!strcmp(szFileExt, "MA3")) {
			/* TO-DO */
		} else {
			QrioLog("[ERROR] Not Capable the File Type, FILE=%s, FILE_EXT=%s\n", szFileName, szFileExt);
			return -1;
		}

		pp1 = pp2 +1;
	}

	/* 텍스트 파일의 크기 확인 */
	if (nMmsTxtSize > 2 * 1024) {
		QrioLog("[INFO] MMS Size is Over, MMS_TXT_SIZE=%dbyte, LIMIT_MMS_TXT_SIZE=2kbyte\n", (int)nMmsTxtSize);
		return -1;
	}

	/* 이미지 파일의 크기 확인 */
	if (nMmsImgSize > 60 * 1024) {
		QrioLog("[INFO] MMS Size is Over, MMS_IMG_SIZE=%dbyte, LIMIT_MMS_IMG_SIZE=60kbyte\n", (int)nMmsImgSize);
		return -1;
	}

	return 1;
}

int fnMakeMmsTxt(char *szDirPath, char *cmid, char *szBody, char *szAttachFiles)
{
	char szFileName[EXT_SIZE_128];
	char szFileExt[EXT_SIZE_128];
	char *pp1, *pp2;
	char *szConvBody;
	char szTmp[EXT_SIZE_128];

	FILE *fp;

	/* msg_body 값이 없을 때는 종료 */
	if (!strcmp(szBody, "")) {
		return 1;
	}

	if (strlen(szAttachFiles) > 3) {
		if (szAttachFiles[strlen(szAttachFiles)-1] != '|')
			strcat(szAttachFiles, "|");
	}
	NonSpace(szAttachFiles);

	memset(szTmp, 0x00, sizeof(szTmp));
	strcpy(szTmp, szAttachFiles);
	pp1 = szTmp;
	while (pp2 = strstr(pp1, "|")) {
		*pp2 = '\0' ;

		memset(szFileName, 0x00, sizeof(szFileName));
		strcpy(szFileName, pp1);

		memset(szFileExt, 0x00, sizeof(szFileExt));
		get_upper_file_ext(szFileExt, szFileName);

		/* TXT 파일이 있을 때는 종료 */
		if (!strcmp(szFileExt, "TXT")) {
			if (strcmp(szBody, ""))
				QrioLog("[INFO] TXT File is Exist, FILE=%s, MSG_BODY=%s\n", szFileName, szBody);
			return 1;
		}

		pp1 = pp2 +1;
	}

	memset(szFileName, 0x00, sizeof(szFileName));
	sprintf(szFileName, "%s/%s.txt", szDirPath, cmid);
	if (!(fp = fopen(szFileName, "wb"))) {
		QrioLog("[ERROR] Failed to Open TXT File, FILE=%s\n", szFileName);
		return -1;
	}

	/* \n, \r\n 이 함께 있을 수 있으므로 2번의 치환 */
	szConvBody = (char *)replaceAll(szBody, "\r\n", "\n");
	szConvBody = (char *)replaceAll(szConvBody, "\n", "\r\n");

	fprintf(fp, szConvBody);
	fclose(fp);

	QrioLog("[OK] Save a TXT File, FILE=%s\n", szFileName);

	strcat(szAttachFiles, cmid);
	strcat(szAttachFiles, ".txt");

	return 1;
}

int fnGetMmsBody(char *szBody, char *szAttachFiles)
{
	char szFileName[EXT_SIZE_128];
	char szFileExt[EXT_SIZE_128];
	char szFileType[EXT_SIZE_128];
	char *pp1, *pp2;
	char szSubBody[EXT_SIZE_128];
	char szTmp[EXT_SIZE_128];

	int nLineCnt = 0;

	memset(szBody, 0x00, sizeof(szBody));

	if (strlen(szAttachFiles) > 3) {
		if (szAttachFiles[strlen(szAttachFiles)-1] != '|')
			strcat(szAttachFiles, "|");
	}

	memset(szTmp, 0x00, sizeof(szTmp));
	strcpy(szTmp, szAttachFiles);
	pp1 = szTmp;
	while (pp2 = strstr(pp1, "|")) {
		nLineCnt++;

		*pp2 = '\0' ;

		memset(szFileName, 0x00, sizeof(szFileName));
		strcpy(szFileName, pp1);
		if (!strcmp(szFileName, "")) {
			QrioLog("[ERROR] Not Capable the File, FILE=%s\n", szFileName);
			return -1;
		}

		memset(szFileExt, 0x00, sizeof(szFileExt));
		get_upper_file_ext(szFileExt, szFileName);

		memset(szFileType, 0x00, sizeof(szFileType));
		if (!strcmp(szFileExt, "TXT")) {
			strcpy(szFileType, "TXT");
		} else if (!strcmp(szFileExt, "JPG")) {
			strcpy(szFileType, "IMG");
		} else if (!strcmp(szFileExt, "MA3")) {
			strcpy(szFileType, "AUD");
		} else {
			QrioLog("[ERROR] Not Capable the File Type, FILE=%s, FILE_EXT=%s\n", szFileName, szFileExt);
			return -1;
		}

		memset(szSubBody, 0x00, sizeof(szSubBody));
		sprintf(szSubBody, "%s|%s", szFileType, szFileName);

		if (nLineCnt == 1) {
			strcpy(szBody, szSubBody);
		} else {
			strcat(szBody, "\n");
			strcat(szBody, szSubBody);
		}

		pp1 = pp2 +1;
	}

	return 1;
}

int reconfirmReport(int nSockFd, char *umid)
{
	char szSendStr[EXT_MAX_SIZE];
	char szReadStr[EXT_SIZE_1024];

	memset(szSendStr, 0x00, sizeof(szSendStr));
	sprintf(szSendStr, "%08dRE%s", 2 + strlen(umid), umid);
	if (fnTcpWrite(nSockFd, szSendStr, strlen(szSendStr)) < 0) {
		QrioLog("[ERROR]Failed to Send, Sent String=%s\n", szSendStr);
		return -1;
	}

	memset(szReadStr, 0x00, sizeof(szReadStr));
	if (fnGetSockStr(nSockFd, szReadStr) < 0) {
		QrioLog("[ERROR]Failed to Receive, Sent String=%s, Received String=%s\n", szSendStr, szReadStr);
		return -1;
	}

	if (strstr(szReadStr, "OK")) {
		QrioLog("[OK] Reconfirm a Report, UMID=%s, CODE=%s\n", umid, szReadStr);
	} else {
		QrioLog("[ERROR]Failed to Reconfirm a Report, Sent String=%s, Received String=%s\n", szSendStr, szReadStr);
	}

	return 1;
}
