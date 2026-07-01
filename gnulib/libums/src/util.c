#include "util.h"

char *daemonName;

int SearchIniAppName(FILE *fdIniFile, char *szAppName)
{
	char szRecBuf[255];
	char *pStart, *pEnd;

	while (1)
	{
		if(fgets(szRecBuf, sizeof(szRecBuf), fdIniFile) == NULL) return -1;
		for(pStart = szRecBuf; *pStart == ' '; pStart++);
		if(*pStart != '[') continue;
		if((pEnd = (char*)strchr(szRecBuf,']')) == NULL) continue;

		for(pStart++; *pStart == ' '; pStart++);
		for(pEnd--; *pEnd == ' '; pEnd--);
		*(++pEnd) = '\0';

		if(strcmp(pStart,szAppName) != 0) continue;
		break;
	}
	return 0;
}


int SearchIniKeyName(FILE *fdIniFile, char *szKeyName, char *szTarget, int iTargetLen)
{
	char szRecBuf[255];
	char *pStart, *pEnd, *pTarget;

	while(1)
	{
		if(fgets(szRecBuf, sizeof(szRecBuf), fdIniFile) == NULL) return -1;

		for(pStart = szRecBuf; *pStart == ' '; pStart++ );
		switch (*pStart)
		{
			case '[' :  return  -1;	/* Next App Name */
			case '#' :
			case ';' :
			case '\n':
			case '/' :  continue;	/* Comment */
			default  :  break;
		}
		if ((pEnd = (char *)strchr(pStart,'=')) == NULL) continue;
		pTarget = pEnd + 1;

		for(pEnd--; *pEnd == ' '; pEnd--);
		*(++pEnd) = '\0';

		if(strcmp(pStart, szKeyName) != 0) continue;
		break;
	}

	for(;*pTarget == ' '; pTarget++);
	pEnd = pTarget + (strlen(pTarget));
	for(pEnd--; (*pEnd==' ')||(*pEnd=='\n'); pEnd--);
	*(++pEnd) = '\0';

	if(iTargetLen > strlen(pTarget)) strcpy(szTarget, pTarget);
	else
	{
		memcpy(szTarget, pTarget, iTargetLen);
		szTarget[iTargetLen-1] = '\0';
	}

	return 0;	/* FIND O.K */
}


int GetIniString(char *szAppName, char *szKeyName, char *szDefStr, char *szTarget, int iTargetLen, char *szJobName)
{
	FILE *fdIniFile;
	char szFileName[100];

	sprintf(szFileName, "%s/config/%s.ini", getenv("UDSROOT"), szJobName);

	fdIniFile = fopen(szFileName,"r");
	if(fdIniFile == NULL)
	{
		QrioLog("Failed to Open a File, FILE=%s, ERRNO=%d\n", szFileName, errno);
		strncpy (szTarget,szDefStr,iTargetLen);

		fclose(fdIniFile);
		return -1;
	}

	if(SearchIniAppName(fdIniFile,szAppName) < 0)
	{
		QrioLog("Failed to SearchAppName, szAppName=%s\n", szAppName);
		strncpy(szTarget, szDefStr, iTargetLen);
		fclose(fdIniFile);
		return -1;
	}

	if(SearchIniKeyName(fdIniFile,szKeyName,szTarget,iTargetLen) < 0)
	{
		QrioLog("Failed to SearchIniKeyName, szKeyName=%s\n", szKeyName);
		strncpy (szTarget, szDefStr, iTargetLen);
		fclose (fdIniFile);
		return -1;
	}
	fclose (fdIniFile);
	return strlen(szTarget);
}


int GetIniInt(char *szAppName, char *szKeyName, char *szFileName)
{
	char szBuf[30];
	int iRetCode;

	iRetCode = GetIniString(szAppName, szKeyName, NULL, szBuf, sizeof(szBuf), szFileName);
	if (iRetCode<0)
	{
		QrioLog("Failed to GetIniString, szFileName=%s, szAppname=%s, szKeyName=%s\n",
			szFileName,szAppName,szKeyName);
		return -1;
	}
	return atoi(szBuf);
}


int GetDateTime(char *szDate)
{
	struct tm *t;
	long tnow;

	tnow = time(NULL);
	t = localtime(&tnow);
	sprintf (szDate, "%04d%02d%02d%02d%02d%02d",
		t->tm_year+1900, t->tm_mon+1, t->tm_mday,
		t->tm_hour, t->tm_min, t->tm_sec);
	return 0;
}


int GetLogCurrentDate(char *currtime)
{
	time_t  tmt;
	struct tm *calptr;

	time(&tmt);
	calptr = (struct tm *)malloc(sizeof(struct tm));
	localtime_r(&tmt, calptr);
	strftime(currtime, 30, "%b %d %H:%M:%S", calptr);

	free(calptr);
	return 0;
}


char *GetUserHomeName(char *name)
{
	char *cp;
	struct passwd *pw;

	pw = NULL;
	cp = NULL;
	pw = getpwnam(name);
	if (pw==NULL) return cp;
	cp = pw->pw_dir;
	return cp;
}


int CreateLogDir()
{
	char filename[256];

	memset(filename, 0, sizeof(filename));
	sprintf(filename, "%s/log/%s", getenv("UDSROOT"), daemonName);

	if(make_dir(filename, 0777) < 0)
		return -1;
	else
		return 1;
}


int QrioLog(const char *fmt, ...)
{
	va_list ap;
	char buf[4096];

	if (!strcmp(LOG_ENABLE, "Y")) {
		va_start(ap, fmt);
		vsprintf(buf, fmt, ap);
		va_end(ap);

		write(1, buf, strlen(buf));
	}

	return 1;
}


int make_dir(char *path, mode_t mode)
{
	char *str, *last_p;
	char tmpBuff[512];
	char tmpPath[256];

	umask(0);

	memset(tmpPath, 0x00, sizeof(tmpPath));
	strcpy(tmpBuff, path);
	last_p = tmpBuff;

	while( (str = (char *)strtok_r(last_p, "/", &last_p) ) != NULL )
	{
		strcat(tmpPath, "/");
		strcat(tmpPath, str);

		if( access( tmpPath, 0 ) != 0 )
		{
			if( mkdir(tmpPath, mode) < 0 )
			{
				if (errno != EEXIST)
				{
					printf("Failed to Make a Dir, PATH=%s, ERRNO=%d\n", path, errno);
					return -1;
				}
			}
		}
	} /* end of while */

	return 0;
}


void logging(char *fname, char *msg)
{
	printf("logging[%s][%s]\n", fname, msg);
}

/*
int makedir(char *path)
{
	DIR *o_dir;
	if((o_dir = opendir(path))==NULL)
	{
		if( mkdir(path,0777) < 0)
			return -1;
		else return 1;
	}
	else
	{
		closedir(o_dir);
		return 1;
	}
}
*/

int MakeLevelDir(int MaxLevel, char *path)
{
	char szPath[] = "level";
	char szSavePath[MAXPATHSIZE+1];
	int i;

	for( i=0; i<=MaxLevel; i++ )
	{
		memset(szSavePath, 0x00, sizeof(szSavePath));
		sprintf(szSavePath, "%s/%s%d", path, szPath, i);
		if( make_dir(szSavePath, 0777) < 0 )
			return -1;
	}
	return 0;
}


char *strcut(char *str)
{
	int n;

	n = strlen(str);

	if(n == 0) return str;
	else
	{
		while(1)
		{
			n--;
			if(str[n] != ' ' && str[n] != '\n')
				break;
		}
		str[n+1] ='\0';

		return str;
	}
}


char *copy_str1(const char *string)
{
	return string ? strcpy ((char *) calloc (1, 1 + strlen (string)),string) : 0;
}


void *copy_str2(char *optarg)
{
	return (void *)strdup(optarg);
}


void SetId()
{
	char UserId[80];
	char GroupId[80];

	sprintf(UserId, "%s", getenv("USERID"));
	sprintf(GroupId, "%s", getenv("GROUPID"));

	setuid(atoi(UserId));
	setgid(atoi(UserId));
}


int TimeMod(int divisor)
{
	time_t current_t;
	int dividend;
	int remainder;

	time(&current_t);
	dividend = (int)current_t;
	remainder = current_t % divisor;
	return remainder;
}


char *itoa(int a)
{
	char b[100];

	sprintf( b, "%d", a );

	return b;
}


void to_lower(char *str)
{
	int i;
	char c;
	if (!str)
		return;

	for(i=0; (c = str[i]) != (int)NULL; i++)
	{
		str[i] = tolower(c);
	}
}

void to_upper(char *str)
{
	int i;
	char c;
	if (!str)
		return;

	for(i=0; (c = str[i]) != (int)NULL; i++)
	{
		str[i] = toupper(c);
	}
}
