#include "biz_recv.h"

int recvBegin(char* ip, char* port, char* id, char* pw,int* ret)
{
	return fnConnectGW(ip, port, id, pw,ret);
}

int recvEnd(int nSockFd)
{
	fnSocketClose(nSockFd);
	return 1;
}

int recvReport(int nSockFd, rep_t *_rep)
{
	int nRet = 1;

	char szMaxBytes[EXT_SIZE_128];
	char szBuff[EXT_SIZE_128];

	nRet = fnSelectSocket(nSockFd, 30);
	if (nRet < 0) {
		QrioLog("[ERROR] Failed to Select a Socket, RET=%d\n", nRet);
		return -1;
	}

	memset(szMaxBytes, 0x00, sizeof(szMaxBytes));
	fnTcpReadLine(nSockFd, szMaxBytes, 8);

	nRet = fnReceive(nSockFd, atoi(szMaxBytes), _rep);

	if (nRet == IS_PING) {
		sprintf(szBuff, "%08dOK", 2);

		nRet = fnTcpWriteLine(nSockFd, szBuff, strlen(szBuff));
/*
		if (nRet < 0) {
			QrioLog("[ERROR] Failed to Send, Sent String=%s, RET=%d\n", szBuff, nRet);
			return -1;
		}
*/
#ifdef DEBUG
		QrioLog("[DEBUG] Send a Ping, Sent String=%s\n", szBuff);
#endif
	} else if (nRet < 0) {
		sprintf(szBuff, "%08dNO", 2);

		nRet = fnTcpWriteLine(nSockFd, szBuff, strlen(szBuff));
		if (nRet < 0) {
			QrioLog("[ERROR] Failed to Send, Sent String=%s, RET=%d\n", szBuff, nRet);
			return -1;
		}
	}
	else {
		if (nRet < 0)
			sprintf(szBuff, "%08dNO", 2);
		else
			sprintf(szBuff, "%08dOK", 2);

		nRet = fnTcpWriteLine(nSockFd, szBuff, strlen(szBuff));
		if (nRet < 0) {
			QrioLog("[ERROR] Failed to Send, Sent String=%s, RET=%d\n", szBuff, nRet);
			return -1;
		}
	}

	return 1;
}

int fnReceive(int nSockFd, int nSize, rep_t *_rep)
{
	int nRet = 1;
	char szOpcode[3];
	char *pszIdx, *pszEnd;
	char szBuff[EXT_SIZE_1024];

	memset(szBuff, 0x00, sizeof(szBuff));
	nRet = fnTcpReadLine(nSockFd, szBuff, nSize);
	if (nRet < 0) {
		QrioLog("[ERROR] Failed to Receive a Report, RET=%d\n", nRet);
		return -1;
	}

	memset(szOpcode, 0x00, sizeof(szOpcode));
	memcpy(szOpcode, szBuff, 2);

#ifdef DEBUG
	QrioLog("[DEBUG] PACKET=%s\n", szBuff);
#endif

	if (!strcmp(szOpcode, "PI"))    return IS_PING;

	if (strcmp(szOpcode, "RE"))     return NO_REP;

	if (pszIdx = strstr(szBuff, "DEVICE:=")) {
		pszEnd = strchr(pszIdx+1, '\n');
		*pszEnd = '\0';
		strcpy(_rep->device, pszIdx + strlen("DEVICE:="));
	}

	if (pszIdx = strstr(pszEnd+1, "CMSGID:=")) {
		pszEnd = strchr(pszIdx+1, '\n');
		*pszEnd = '\0';
		strcpy(_rep->cmid, pszIdx + strlen("CMSGID:="));
	}

	if (pszIdx = strstr(pszEnd+1, "MSGID:=")) {
		pszEnd = strchr(pszIdx+1, '\n');
		*pszEnd = '\0';
		strcpy(_rep->umid, pszIdx + strlen("MSGID:="));
	}

	if (pszIdx = strstr(pszEnd+1, "PHONE:=")) {
		pszEnd = strchr(pszIdx+1, '\n');
		*pszEnd = '\0';
		strcpy(_rep->dest_phone, pszIdx + strlen("PHONE:="));
	}

	if (pszIdx = strstr(pszEnd+1, "TO_NAME:=")) {
		pszEnd = strchr(pszIdx+1, '\n');
		*pszEnd = '\0';
		strcpy(_rep->dest_name, pszIdx + strlen("TO_NAME:="));
	}

	if (pszIdx = strstr(pszEnd+1, "UNIXTIME:=")) {
		pszEnd = strchr(pszIdx+1, '\n');
		*pszEnd = '\0';
		strcpy(_rep->delivery_time, pszIdx + strlen("UNIXTIME:="));

		strcpy(_rep->report_time, _rep->delivery_time);
	}

	if (pszIdx = strstr(pszEnd+1, "PAGES:=")) {
		pszEnd = strchr(pszIdx+1, '\n');
		*pszEnd = '\0';
		strcpy(_rep->use_page, pszIdx + strlen("PAGES:="));
	}

	if (pszIdx = strstr(pszEnd+1, "USETIME:=")) {
		pszEnd = strchr(pszIdx+1, '\n');
		*pszEnd = '\0';
		strcpy(_rep->use_time, pszIdx + strlen("USETIME:="));
	}

	if (pszIdx = strstr(pszEnd+1, "RESULT:=")) {
		pszEnd = strchr(pszIdx+1, '\n');
		*pszEnd = '\0';
		strcpy(_rep->call_status, pszIdx + strlen("RESULT:="));
	}

	if (pszIdx = strstr(pszEnd+1, "SNRESULT:=")) {
		pszEnd = strchr(pszIdx+1, '\n');
		*pszEnd = '\0';
		strcpy(_rep->sn_result, pszIdx + strlen("SNRESULT:="));
	}

	if (pszIdx = strstr(pszEnd+1, "WAPINFO:=")) {
		pszEnd = strchr(pszIdx+1, '\n');
		*pszEnd = '\0';
		strcpy(_rep->wap_info, pszIdx + strlen("WAPINFO:="));
	}

	if (pszIdx = strstr(pszEnd+1, "USERDATA:=")) {
		pszEnd = strchr(pszIdx+1, '\n');
		*pszEnd = '\0';
		strcpy(_rep->cinfo, pszIdx + strlen("USERDATA:="));
	}

#ifdef DEBUG
	QrioLog("[DEBUG] DEVICE=%s, CMID=%s, UMID=%s\n", _rep->device, _rep->cmid, _rep->umid);
	QrioLog("[DEBUG] DEST_PHONE=%s, DEST_NAME=%s, REPORT_TIME=%s\n", _rep->dest_phone, _rep->dest_name, _rep->delivery_time);
	QrioLog("[DEBUG] CALL_STATUS=%s, SN_RESULT=%s, WAPINFO=%s, CINFO=%s\n", _rep->call_status, _rep->sn_result, _rep->wap_info, _rep->cinfo);
#endif

	return 1;
}
