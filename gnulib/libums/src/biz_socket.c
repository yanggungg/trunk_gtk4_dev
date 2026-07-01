#include <poll.h>
#include "biz_socket.h"

int fnConnectGW(char *szGwIp, char *szGwPort, char *szGwId, char *szGwPw, int* ret)
{
	int nRet = 1;
	int nSockFd = 0;

	nSockFd = fnSocketOpen(szGwIp, szGwPort);
	if (nSockFd < 0) {
		QrioLog("[ERROR] Failed to Connect, IP=%s, PORT=%s\n", szGwIp, szGwPort);
		*ret = -1;
	}
	nRet = fnBizStart(nSockFd, szGwId, szGwPw);
	if (nRet < 0) {
		QrioLog("[ERROR] Failed to Authenticate\n");
		*ret =  -2;
	}

	return nSockFd;
}

int fnBizSend(int nSockFd, char *str, char *cmid, char *szFileSpool)
{
	int nRet = 1;
	char device[128];

	fnGetValueOfKey(str, "DEVICE:=", device);

	if (!strcmp(device, "sms") || !strcmp(device, "wap") || !strcmp(device, "sms_inbound")) {
		nRet = fnSendMsg(nSockFd, str, device, cmid);
		if (nRet < 0) {
			return nRet;
		}
	} else if (!strcmp(device, "fax") || !strcmp(device, "phone") || !strcmp(device, "mms")) {
		nRet = fnSendMsgAttachedFile(nSockFd, str, device, cmid, szFileSpool);
		if (nRet < 0) {
			return nRet;
		}
	} else {
		QrioLog("[ERROR] Not Defined the Device, DEVICE=%s\n", device);
		return -2;
	}

	return 1;
}

int fnSendMsgAttachedFile(int nSockFd, char *str, char *device, char *cmid, char *szFileSpool)
{
	int nRet = 1;
	char *pp1, *pp2;
	char szfile[128];
	char szfullpath[256];
	char szfilename[256];

	memset(szfilename, 0x00, sizeof(szfilename));
	fnGetValueOfKey(str, "ATTACH_FILE:=", szfilename);

	if (strlen(szfilename) > 3) {
		if (szfilename[strlen(szfilename)-1] != '|')
			strcat(szfilename, "|");
	}

	pp1 = szfilename;

	while (pp2 = strstr(pp1, "|")) {
		*pp2 = '\0';

		memset(szfile, 0x00, sizeof(szfile));
		strcpy(szfile, pp1);

		memset(szfullpath, 0x00, sizeof(szfullpath));
		sprintf(szfullpath, "%s/%s", szFileSpool, szfile);

		if (!access(szfullpath, F_OK)) {
			if (fnSendFile(nSockFd, szfullpath, cmid, szFileSpool) < 1) {
				return -1;
			}
		} else {
			if (strlen(szfile) > 3) {
				QrioLog("[INFO] Not Found the File, FILE=%s\n", szfullpath);
/*
				return -5;
*/
			}
		}

		pp1 = pp2 +1;
	}

	nRet = fnSendMsg(nSockFd, str, device, cmid);

	return nRet;
}

int fnSendMsg(int nSockFd, char *str, char *device, char *cmid)
{
	int nRet = 1;
	char szSendStr[EXT_MAX_SIZE];
	char szReadStr[EXT_SIZE_1024];
	char szRetStr[EXT_SIZE_1024];

	memset(szSendStr, 0x00, sizeof(szSendStr));

	if (!strcmp(device, "sms")) {
		sprintf(szSendStr, "%08dDS%s", 2 + strlen(str), str);
	} else if (!strcmp(device, "wap")) {
		sprintf(szSendStr, "%08dDW%s", 2 + strlen(str), str);
	} else if (!strcmp(device, "fax")) {
		sprintf(szSendStr, "%08dDF%s", 2 + strlen(str), str);
	} else if (!strcmp(device, "phone")) {
		sprintf(szSendStr, "%08dDP%s", 2 + strlen(str), str);
	} else if (!strcmp(device, "sms_inbound")) {
		sprintf(szSendStr, "%08dDI%s", 2 + strlen(str), str);
	} else if (!strcmp(device, "mms")) {
		sprintf(szSendStr, "%08dDM%s", 2 + strlen(str), str);
	} else {
		QrioLog("[INFO] Not Defined the Device, Set Device as SMS, DEVICE=%s\n", device);
		sprintf(szSendStr, "%08dDS%s", 2 + strlen(str), str);
	}

	if (fnTcpWrite(nSockFd, szSendStr, strlen(szSendStr)) < 0) {
		QrioLog("[ERROR] Failed to Send a Msg, DEVICE=%s, CMID=%s, Sent String=%s\n",
			device, cmid, szSendStr);
		return -1;
	}

	memset(szReadStr, 0x00, sizeof(szReadStr));
	if (fnGetSockStr(nSockFd, szReadStr) < 0) {
		QrioLog("[ERROR] Failed to Receive, DEVICE=%s, CMID=%s, Sent String=%s, Received String=%s\n",
			device, cmid, szSendStr, szReadStr);
		return -1;
	}

	memset(szRetStr, 0x00, sizeof(szRetStr));
	nRet = fnIsValidData(szReadStr, szRetStr);
	if (nRet < 1) {
		if (!strcmp(szRetStr, "R080")) {
			QrioLog("[ERROR] Failed to Send a Msg, DEVICE=%s, CMID=%s, Reason=Access Denied\n",
				device, cmid);
		} else {
			QrioLog("[ERROR] Failed to Send, DEVICE=%s, CMID=%s, CODE=%s, Sent String=%s\n",
				device, cmid, szRetStr, szSendStr);
		}
		return nRet;
	}

	QrioLog("[OK] Send a Msg, DEVICE=%s, CMID=%s, UMID=%s\n", device, cmid, szReadStr+2);

	return 1;
}

int fnSendFile(int nSockFd, char *szFilePath, char *cmid, char *szFileSpool)
{
	int nRet = 1;
	int fd;
	int nReadSize;
	int nFileSize;
	char szRetStr[EXT_SIZE_1024];
	char szReadBuff[EXT_SIZE_1024+1];
	char szFileName[EXT_SIZE_128];
	char szSuccFilePath[EXT_SIZE_128];
	char szFailFilePath[EXT_SIZE_128];
	char szTmpBuff[EXT_SIZE_1024];
	char szSendBuff[EXT_SIZE_1024];

#ifdef DEBUG
	QrioLog("[DEBUG] Start to Send a File, SOCKFD=%d, FILE=%s\n", nSockFd, szFilePath);
#endif

	nFileSize = get_filesize(szFilePath);
	if (nFileSize < 0) {
		QrioLog("[ERROR] Wrong File's Size, FILE=%s\n", szFilePath);
		return -1;
	}

	strcpy(szFileName, rindex(szFilePath, '/') + 1);

	memset(szTmpBuff, 0x00, sizeof(szTmpBuff));
	memset(szSendBuff, 0x00, sizeof(szSendBuff));

	sprintf(szTmpBuff, "FILENAME:=%s\nFILESIZE:=%d\n", szFileName, nFileSize);
	sprintf(szSendBuff, "%08dFI%s", 2 + strlen(szTmpBuff), szTmpBuff);

	/* Send a Header */
	nRet = fnTcpWrite(nSockFd, szSendBuff, strlen(szSendBuff));

	if (nRet < 0) {
		QrioLog("[ERROR] Failed to Send a Header, Sent String=%s\n", szSendBuff);
		return -1;
	}

	fd = open(szFilePath, O_RDONLY);
	if (fd < 0) {
		QrioLog("[ERROR] Failed to Open a File, FILE=%s, ERRNO=%d\n", szFilePath, errno);
		return -2;
	}

	while (1) {
		memset(szReadBuff, 0x00, sizeof(szReadBuff));
		nReadSize = read(fd, szReadBuff, EXT_SIZE_1024);
		if (nReadSize < 0) {
			QrioLog("[ERROR] Failed to Read a File, FILE=%s, ERRNO=%d\n", szFilePath, errno);
			close(fd);
			return -1;
		}

#ifdef DEBUG
		QrioLog("[DEBUG] FILE=%s, The Length of the Reading Line=%d\n", szFilePath, nReadSize);
#endif
		if (nReadSize == 0) {
			break;
		}

		nRet = fnTcpWrite(nSockFd, szReadBuff, nReadSize);
		if (nRet < 0) {
			QrioLog("[ERROR] Failed to Send a File, Sent String=%s\n", szReadBuff);
			close(fd);

			return -1;
		}
	}
	close(fd);

	memset(szReadBuff, 0x00, sizeof(szReadBuff));
	if (fnGetSockStr(nSockFd, szReadBuff) < 0) {
		return -2;
	}

	memset(szRetStr, 0x00, sizeof(szRetStr));
	nRet = fnIsValidData(szReadBuff, szRetStr);
	if (nRet < 1) {
		if (!strcmp(szRetStr, "R080")) {
			QrioLog("[ERROR] Failed to Send, Reason=Access Denied\n", __LINE__);
		} else {
			QrioLog("[ERROR] Failed to Send, CODE=%s, Sent String=%s\n", szRetStr, szReadBuff);
		}
		return nRet;
	}

	QrioLog("[OK] Send a File, CMID=%s, FILE=%s\n", cmid, szFileName);

	return 1;
}

int fnIsValidData(char *str, char *szRetStr)
{
	char cmd[4];

	if (strlen(str) < 2) {
		return -1;
	}

	memset(cmd, 0x00, sizeof(cmd));
	strncpy(cmd, str, 2);

	if (strlen(str) > 2) {
		strcpy(szRetStr, &str[2]);
	}

	if (!strcmp(cmd, "OK")) {
		return 1;
	}

	return -3;
}

int fnGetValueOfKey(char *data, char *key, char *value)
{
	int nPos;
	char szEndStr[64];
	char szTmpStr[EXT_MAX_SIZE];

	nPos = str_search(data, key);

	if (nPos < 0) return -1;

	memset(szTmpStr, 0x00, sizeof(szTmpStr));

	strcpy(szTmpStr, &data[nPos + strlen(key) ]);

	if (!strncmp(szTmpStr, "<<", 2)) {
		strcpy(szEndStr, &szTmpStr[2]);
		nPos = str_search(szTmpStr, szEndStr);

		if (nPos < 0) return -1;
		szTmpStr[nPos] = '\0';
	} else {
		if (index(szTmpStr, '\r') != NULL)
			*index(szTmpStr, '\r') = '\0';
		if (index(szTmpStr, '\n') != NULL)
			*index(szTmpStr, '\n') = '\0';
	}

	strcpy(value, szTmpStr);
#ifdef DEBUG
	QrioLog("[DEBUG] KEY=%s, VALUE=%s\n", key, value);
#endif
	return 1;
}

int fnSocketOpen(char *hostname, char *servicename)
{
	int nSockFd;
	int nClientPort;
	char szIpAddr[80];

	struct sockaddr_in client_addr;
	struct servent *sp;

	memset(szIpAddr, 0x00, sizeof(szIpAddr));
	if (fnGetHostIp(hostname, szIpAddr) < 0)
		return -1;

	nClientPort = atoi(servicename);

	bzero((char *)&client_addr,sizeof(client_addr));
	client_addr.sin_family= AF_INET;
	client_addr.sin_addr.s_addr = inet_addr(szIpAddr);

	for (;;) {
		client_addr.sin_port = htons(nClientPort);
		nSockFd = socket(AF_INET, SOCK_STREAM, 0);
		if (nSockFd < 0) {
			QrioLog("[ERROR] Failed to Open a Soceket, IP=%s, PORT=%d, ERRNO=%d\n", szIpAddr, nClientPort, errno);
			return -1;
		}
		if (connect(nSockFd,(struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
			QrioLog("[ERROR] Failed to Connect a Socket, IP=%s, PORT=%d, ERRNO=%d\n", szIpAddr, nClientPort, errno);
			close(nSockFd);
			return -1;
		}
		else {
			break;
		}
	}

	QrioLog("[OK] Connect to %s, IP=%s, PORT=%d\n", hostname, szIpAddr, nClientPort);

	return nSockFd;
}

void fnSocketClose(int nSockFd)
{
	shutdown(nSockFd, 2);
	close(nSockFd);
}

int fnGetHostIp(char *hostname, char *ip)
{
	struct hostent *hp;
	char szIp[1024];

	memset(szIp, 0x00, sizeof(szIp));
	hp = gethostbyname(hostname);

	if (hp == NULL) {
		QrioLog("[ERROR] Not Defined the Hostname in /etc/hosts, HOSTNAME=%s\n", hostname);
		return -1;
	}

	if (hp->h_addrtype == AF_INET)
		fnGetIp(hp->h_addr_list, szIp);
	strcpy(ip, szIp);

	return 0;
}

int fnGetIp(char **listptr, char *ip)
{
	struct in_addr *ptr;
	while ((ptr=(struct in_addr *) *listptr++) != NULL)
		strcpy(ip,inet_ntoa(*ptr));
	return 0;
}

int fnBizStart(int nSockFd, char *id, char *pw)
{
	int nRet = 1;
	int nSize;
	char szTmpStr[EXT_SIZE_1024];
	char szSendStr[EXT_SIZE_1024];
	char szReadStr[EXT_SIZE_1024];
	char szRetStr[EXT_SIZE_1024];
	char szMd5Pw[EXT_SIZE_1024];

	memset(szSendStr, 0x00, sizeof(szSendStr));
	memset(szMd5Pw, 0x00, sizeof(szMd5Pw));

	_ums_encrypt_md5(pw, szMd5Pw);
	sprintf(szTmpStr, "USERID:=%s\nPASSWD:=%s\n", id, szMd5Pw);

	sprintf(szSendStr, "%08dAU%s", 2 + strlen(szTmpStr), szTmpStr);

	if (fnTcpWrite(nSockFd, szSendStr, strlen(szSendStr)) < 0) {
		return -1;
	}

	nSize = fnGetSockStr(nSockFd, szReadStr);
	if (nSize < 0) {
		return -1;
	}

	if (fnCheckReturn(szReadStr, szRetStr) < 1) {
		if (!strcmp(szRetStr, "R080")) {
			QrioLog("[ERROR] Failed to Check an Auth, Resaon=Access Denied\n", __LINE__);
		} else {
			QrioLog("[ERROR] Failed to Check an Auth, CODE=%s, Sent String=%s\n", szRetStr, szSendStr);
		}
		return -1;
	}

	if (nSize > 4) {
		nRet = fnBlackListInfo(szRetStr);
		if (nRet < 0)
			return nRet;
	}

	memset(szSendStr, 0x00, sizeof(szSendStr));
	sprintf(szSendStr, "%08dST", 2);

	if (fnTcpWrite(nSockFd, szSendStr, strlen(szSendStr)) < 0) {
		QrioLog("[ERROR] Failed to Send an Auth-Info, Sent String=%s\n", szSendStr);
		return -1;
	}

	if (fnGetSockStr(nSockFd, szReadStr) < 0) {
		QrioLog("[ERROR] Failed to Receive an Auth-Code, Received String=%s\n", szReadStr);
		return -1;
	}

	if (fnCheckReturn(szReadStr, szRetStr) < 1) {
		if (!strcmp(szRetStr, "R080")) {
			QrioLog("[ERROR] Failed to Check an Auth-Code, Reason=Access Denied\n", __LINE__);
		} else {
			QrioLog("[ERROR] Failed to Check an Auth-Code, CODE=%s\n", szRetStr);
		}
		return -1;
	}

/*
	QrioLog("[OK] Authentifaction\n");
*/
	return 1;
}

int fnSendPing(int nSockFd)
{
	int nRet = 1;
	int nSize;
	char szPing[11];
	char szBuff[EXT_SIZE_1024];
	char szRetStr[EXT_SIZE_1024];

	memset(szPing, 0x00, sizeof(szPing));
	sprintf(szPing, "%08dPI", 2);

	if (fnTcpWrite(nSockFd, szPing, strlen(szPing)) < 0) {
		QrioLog("[ERROR] Failed to Send a Ping, SZPING=%s\n", szPing);
		return -1;
	}

	memset(szBuff, 0x00, sizeof(szBuff));
	nRet = fnTcpReadLine(nSockFd, szBuff, 8);
	if (nRet == 0) {
		QrioLog("[ERROR] Failed to Receive a Pong, Received String=%s\n", szBuff);
		return -1;
	}

	if (nRet != 8 && nRet != strlen(szBuff)) {
		QrioLog("[ERROR] Wrong Size Of the Received String, RET=%d, LENGTH=%d\n", nRet, strlen(szBuff));
		return -1;
	}

	nSize = atoi(szBuff);

	memset(szBuff, 0x00, sizeof(szBuff));
	nRet = fnTcpReadLine(nSockFd, szBuff, nSize);

	nRet = fnCheckReturn(szBuff, szRetStr);
	if (nRet == 1) {
		return 1;
	} else if (nRet == 0) {
		if (!strcmp(szRetStr, "R080")) {
			QrioLog("[ERROR] Failed to Check an Auth, Resaon=Access Denied\n", __LINE__);
		} else {
			QrioLog("[ERROR] Failed to Check an Auth, CODE=%s, STR=%s\n", szRetStr, szBuff);
		}
		return -1;
	} else {
		QrioLog("[ERROR] Failed to Check an Auth, CODE=%s, STR=%s\n", szRetStr, szBuff);
		return -1;
	}
}

int fnTcpWrite(int nSockFd,char *buff, int szbyte)
{
	int nSendSize = 0;

	nSendSize = write(nSockFd,buff,szbyte);
	if (nSendSize < 0)
		QrioLog("[ERROR] Failed to write, ERRNO=%d\n", errno);
	else if (nSendSize == 0)
		QrioLog("[ERROR] Not Found the Sent Data\n", __LINE__);
	return nSendSize;
}
#define NOTIFY_TIME 5
int fnTcpReadLine(register int nfd, register char *szReadPtr, register int nMaxBytes)
{
	int nleft, nReadCnt;
	nleft = nMaxBytes;
	unsigned int prev_time=0;
	int flag;

	flag = fcntl(nfd, F_GETFL, 0);
	fcntl(nfd, F_SETFL, flag | O_NONBLOCK);

	// to prohibit the hanging problem in the network.
	struct timeval current_time;
	gettimeofday(&current_time, NULL);
	prev_time = current_time.tv_sec + NOTIFY_TIME;
	//alarm(5);
	while (nleft > 0) {		
		nReadCnt = recv(nfd, szReadPtr, nleft, MSG_NOSIGNAL);
		//if (nReadCnt < 0)
		//	return nReadCnt;
		if (nReadCnt == 0)
			break;
		gettimeofday(&current_time, NULL);
		if(current_time.tv_sec > prev_time)
		{
			printf("Timeout : current_time.tv_sec[%ld]\n",current_time.tv_sec);
			return -1;
		}
		if(nReadCnt > 0)
		{
			nleft -= nReadCnt;
			szReadPtr += nReadCnt;
		}
	}
	//alarm(0);

	return (nMaxBytes - nleft);
}

int fnTcpWriteLine(register int nfd, register char *szWritePtr, register int nMaxBytes)
{
	int nLeft, nWritten;

	nLeft = nMaxBytes;

	while (nLeft > 0) {
		nWritten = write(nfd, szWritePtr, nLeft);
		if (nWritten <= 0)
			return nWritten;

		nLeft -= nWritten;
		szWritePtr += nWritten;
	}

	return (nWritten - nLeft);
}

int fnCheckReturn(char *str, char *szRetStr)
{
	char cmd[4];

	if (strlen(str) < 2) {
		return -1;
	}

	memset(cmd, 0x00, sizeof(cmd));
	strncpy(cmd, str, 2);

	if (strlen(str) > 2) {
		strcpy(szRetStr, &str[2]);
	}

	if (!strcmp(cmd, "OK")) {
		return 1;
	}
	else if (!strcmp(cmd, "NO")) {
		return 0;
	}

	return -1;
}

int fnGetSockStr(int nSockFd, char *str)
{
	int nRetSize;
	int nReadSize;
	char szReadBuff[EXT_SIZE_1024];

	memset(szReadBuff, 0x00, sizeof(szReadBuff));
	nRetSize = fnTcpReadLine(nSockFd, szReadBuff, 8);

	if (nRetSize == 0) {
		return -1;
	}

	if (nRetSize != 8 && nRetSize != strlen(szReadBuff)) {
		return -1;
	}

	nReadSize = atoi(szReadBuff);

	memset(str, 0x00, sizeof(str));
	nRetSize = fnTcpReadLine(nSockFd, str, nReadSize);

	if (nRetSize != nReadSize && nRetSize != strlen(str)) {
		return -1;
	}

	return nReadSize;
}

int fnSelectSocket(int nSockFd, int tval)
{
	fd_set readSet, writeSet;
	struct timeval tv;
	int status;

	FD_ZERO(&readSet);
	FD_SET(nSockFd, &readSet);

	tv.tv_sec = tval;
	tv.tv_usec = 0;

	status = select(nSockFd+1, &readSet, NULL, NULL, &tv);

	FD_ISSET(nSockFd, &readSet);

	return status;
}

int fnBlackListInfo(char *str)
{
	char *pp1, *pp2;
	char szPack[1024*10];
	char szCode[2];
	char szPhone[15];
	char szFile[128];

	FILE *fp;

	if (access(BLK_PATH, R_OK) != 0) {
		if (make_dir(BLK_PATH, 0755) > -1) {
			QrioLog("[OK] Make a Blacklist Directory, DIR=%s\n", BLK_PATH);
		}
	}

	memset(szPack, 0x00, sizeof(szPack));
	strcpy(szPack, str);

	if (strlen(szPack) > 10) {
		if (!strstr(szPack, "|"))
			strcat(szPack, "|");
	}
	QrioLog("[INFO] Blacklist, BLK=%s\n", szPack);

	pp1 = szPack;

	while (pp2 = strstr(pp1, "|")) {
		*pp2 = '\0';

		memset(szCode, 0x00, sizeof(szCode));
		memset(szPhone, 0x00, sizeof(szPhone));

		strncpy(szCode, pp1, 1);
		strcpy(szPhone, pp1 + 1);

		if (szCode[0] == 'A') {
			memset(szFile, 0x00, sizeof(szFile));
			sprintf(szFile, "%s/%s", BLK_PATH, szPhone);

			if (!(fp = fopen(szFile, "wb"))) {
				QrioLog("[ERROR] Failed to Open a Blacklist File, FILE=%s\n", szFile);
				return -1;
			}
			fclose(fp);
			QrioLog("[OK] Add to Blacklist, PHONE=%s\n", szPhone);
		} else if (szCode[0] == 'D') {
			memset(szFile, 0x00, sizeof(szFile));
			sprintf(szFile, "%s/%s", BLK_PATH, szPhone);
			unlink(szFile);
			QrioLog("[OK] Remove from Blacklist, PHONE=%s\n", szPhone);
		} else {
			QrioLog("[ERROR] Unknown CODE, CODE=%s, PHONE=%s\n", szCode, szPhone);
		}

		pp1 = pp2 +1;
	}

	return 1;
}
