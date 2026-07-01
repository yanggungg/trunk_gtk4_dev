#include "qfile.h"

int WritePid(char *prog, int iPid)
{
	char filename[80];
	char szStr[80];
	FILE *fd;

	if( getenv("UDSROOT") == NULL ){
		fprintf(stderr, "Failed to Get Configuration [UDSROOT], ERRNO=%d\n", errno);
		return -1;
	}

	sprintf(filename, "%s/%s/%s", getenv("UDSROOT"), PID_DIR, prog);
	if( ( fd = fopen( filename, "w" ) ) == NULL ){
		QrioLog("Failed to Make a PID File, FILE=%s\n", filename);
		return 0;
	}
	sprintf(szStr, "%d\n", iPid);
	fprintf(fd, szStr);
	fclose(fd);
	return SUCCESS;
}


/* watch process with saving pid (file) */
int WatchProcess(int *childPids)
{
	int i;
	int retcd;

	for(i=0; i<MAXPIDCOUNT; i++)
	{
		if(childPids[i] == 0) break;
		retcd = kill(childPids[i], 0);

		if(retcd<0) {
			QrioLog("Child Process Down, PID=%d\n", childPids[i]);
			return (-1);
		}
	}
	return (0);
}


int QueueMove(char *src, char *dest_phone, int seconds)
{
	struct tm when;
	time_t now, result;
	struct utimbuf buf;

	time(&now);

	when = *localtime(&now);
	when.tm_sec += seconds;

	if( (result = mktime( &when )) == (time_t)-1 )
	return -1;

	if(rename(src, dest_phone) == 0)	{
		buf.modtime = result;
		utime(dest_phone, &buf);
		return (1);
	}
	else return (-1);
}


int QueueMoveForReserve(char *src, char *dest_phone, int send_time, int seconds)
{
	struct tm when;
	struct utimbuf buf;
	time_t recvtime, result;

	recvtime = (time_t)send_time;
	when = *localtime(&recvtime);
	when.tm_sec += seconds;

	if( (result = mktime( &when )) == (time_t)-1 )
	return -1;

	if(rename(src, dest_phone) == 0)	{
		buf.modtime = result;
		utime(dest_phone, &buf);
		return (1);
	}
	else return (-1);
}


int FileDown(int rfd, int wfd)
{
	int ReadFromFile;
	int SendToClient;
	int BytesToSend;
	int RetBytes;
	char OutBuf[1025];

	lseek(rfd, 0, SEEK_SET);
	BytesToSend = ReadFromFile = SendToClient = 0;

	for(;; )
	{
		BytesToSend = ReadFromFile - SendToClient;

		if(BytesToSend <= 0)	{
			memset(OutBuf, 0x00, 1024 + 1);
			ReadFromFile = read(rfd, OutBuf, 1024);

			if ( ReadFromFile < 0 )			return (-1);
			else if ( ReadFromFile == 0)	return (1);	/* EOF */
			else							BytesToSend = ReadFromFile;

			SendToClient = 0;	/* reset */
		}

		RetBytes = write(wfd, &OutBuf[SendToClient], BytesToSend);

		if ( RetBytes < 0 )	return (-1);
		else SendToClient += RetBytes;
	}
}


int LevelMove(char *fileName, int level, char *spool, char *lastSpool, int levelDelayTime)
{
	int saveLevel;
	char messageId[64];
	char nextLevelPath[256];

	memset(messageId, 0, sizeof(messageId));
	memset(nextLevelPath, 0, sizeof(nextLevelPath));

	saveLevel = level;
	GetLevelAndMessageID(fileName, &level, messageId);
	if(saveLevel == 10) level = saveLevel;

	if(level == 10) sprintf(nextLevelPath, "%s/%s", lastSpool, messageId);
	else	{
		level++;
		sprintf(nextLevelPath, "%s/%s%d/%s", spool, "level", level, messageId);
	}

	if(QueueMove(fileName, nextLevelPath, levelDelayTime) < 0){
		QrioLog("Failed to Move, FROM=%s, TO=%s\n", fileName, nextLevelPath);
		return (-1);
	}
	else QrioLog("Move, FROM=%s, TO=%s\n", fileName, nextLevelPath);
	return 1;
}


int Copy(char *source, char *dest_phone)
{
	int rfd, wfd;
	int ret;

	if((rfd = open(source, O_RDONLY)) < 0) return (-1);
	if((wfd = open(dest_phone, O_WRONLY | O_CREAT , 0775)) < 0) {
		close(rfd);
		return (-1);
	}

	if(FileDown(rfd, wfd) < 0) ret = -1;

	close(rfd);
	close(wfd);

	return 1;
}


int GetLevelAndMessageID(char *src, int *level, char *messageid)
{
	int ch = '/';
	char levelstr[256];
	char leveln[256];
	char dir[256];
	char *pdest;
	int result, ret;

	memset(levelstr, 0x00, sizeof(levelstr));
	memset(leveln, 0x00, sizeof(leveln));
	memset(dir, 0x00, sizeof(dir));

	pdest = strrchr(src, ch);
	result = pdest - src + 1;

	if(pdest != NULL)
	{
		strncpy(messageid, &src[result], strlen(src)-result);
		strncpy(dir, src, result-1);

		pdest = strrchr(dir, ch);
		result = pdest - dir + 1;

		if(pdest != NULL)
		{
			strncpy(levelstr, &dir[result], strlen(dir)-result);
			strncpy(leveln, &levelstr[strlen("level")], strlen(levelstr)-strlen("level"));
			*level= atoi(leveln);
			ret = 1;
		}
		else ret = -1;
	}
	else ret = -1;
	return ret;
}


int UnlinkDir(char *directory, int dir_flag)
{
	DIR  *dp;
	time_t tloc;
	struct dirent *dirp;
	struct stat statbuf;
	char file[256];
	int  ret=1;

	if( (dp = opendir(directory)) == NULL ){
		QrioLog("The DIR is Not Exist, DIR=%s\n", directory);
		return (-1);
	}
	while( (dirp = readdir(dp)) != NULL )
	{
		if( !strcmp(dirp->d_name, ".") || !strcmp(dirp->d_name, "..") ) continue;

		sprintf(file, "%s/%s", directory, dirp->d_name);
		if( lstat(file, &statbuf) != 0 ){
			QrioLog("Failed to lstat\n");
			ret = -1; break;
		}

		time(&tloc);
		if( dir_flag && statbuf.st_mtime > tloc-2 ) continue;

		if( dir_flag ) QrioLog("DESTINATION=%s\n", file);

		if( S_ISDIR(statbuf.st_mode) ){
			if( UnlinkDir(file, 0) < 0 ){
				ret = -1; break;
			} sleep(1);
		} else if( S_ISLNK(statbuf.st_mode) ){
			if( UnlinkFile(file, 1) < 0 ){
				ret = -1; break;
			}
		} else {
			if( UnlinkFile(file, 0) < 0 ){
				ret = -1; break;
			}
		}
	}

	closedir(dp);

	if( !dir_flag && rmdir(directory) != 0 ){
		QrioLog("Failed to Remove a DIR, DIR=%s\n", directory);
	}
	return ret;
}


int UnlinkFile(char *file, int link_flag)
{
	char linkfile[256];
	static int count=0;

	if( link_flag ){
		memset(linkfile, 0x00, sizeof(linkfile));
		if( readlink(file, linkfile, sizeof(linkfile)) == -1 ){
			QrioLog("Failed to readlink, FILE=%s\n", file);
			return -1;
		}
		if( access(linkfile, F_OK) == 0 && unlink(linkfile) != 0 && Exception(linkfile) < 0 ){
			QrioLog("Failed to unlink, LINKED FILE=%s\n", linkfile);
			return -1;
		}
	}
	if( unlink(file) != 0 ){
		QrioLog("Failed to unlink, FILE=%s\n", file);
		return -1;
	}

	count ++;
	if( count > 50 ){
		count=0; sleep(1);
	}
	return 1;
}


int Exception(char *linkfile)
{
	char *token;
	int  i = 0;

	token = strtok(linkfile, "/");
	while( token != NULL )
	{
		i ++;
		if( i==3 && !strcmp(token, "index")) return 1;
		token = strtok(NULL, "/");
	}
	return (-1);
}


/*
 * file copy routine
 */
int copy(char *from, char *to)
{
	FILE *read_file,*write_file;
	int c,lf_cnt;

	if((read_file = fopen(from,"r")) == NULL) {
		return (-1);
	}
	if((write_file = fopen(to,"w")) == NULL) {
		(void)fclose(read_file);
		return (-1);
	}
	lf_cnt = 0;
	while((c = getc(read_file)) != EOF) {
	putc(c,write_file);
	if(c == '\n')
		lf_cnt++;
	}
	(void)fclose(read_file);
	(void)fclose(write_file);
	return (lf_cnt);
}


int move(char *from, char *to)
{
	if (copy(from, to) >= 0) {
		(void) unlink(from);
		return 0;
	}
	else {
		QrioLog("Failed to Move, FROM=%s, TO=%s", from, to);
		return -1;
	}
}


/*
 * [IN]  full file_nm : ex. /UDS/spool/forward/.temp/xml_kOmNeq
 * [OUT] file_nm      : ex. xml_kOmNeq
 */
int get_basename(char *path, char *basename)
{
		int ch = '/';
		char *p;

		if ((p = strrchr(path, ch)) == NULL) {
			QrioLog("Failed to strrchr, S=%s, C=%c\n", path, ch);
			return (-1);
		}
		p++;
		strcpy (basename, p);
		return 0;
}


int get_filesize(char *filename)
{
	struct stat fstat;

	if( stat( filename, &fstat ) ){
		QrioLog("Failed to stat, FILE=%s\n", filename);
		return -1;
	}

	return fstat.st_size;
}


int MakeZeroFile(char *file)
{
	FILE *fp;

	if( ( fp = fopen( file, "w" ) ) == NULL ){
		QrioLog("Failed to Make a Zero File, FILE=%s\n", file);
		return 0;
	}

	fclose(fp);

	return 1;
}


int get_readfile(char *filename, char *str)
{
	FILE *fp;
	char tmp_str[1024];

	if( ( fp = fopen( filename, "r" ) ) == NULL ){
		return -1;
	}

	str[0] = '\0';

	while( fgets( tmp_str, 1024, fp ) ){
		strcat( str, tmp_str );
	}

	fclose( fp );

	return strlen( str );
}


void get_upper_file_ext(char *file_ext, char *file_nm)
{
	char *ptr;

	if( !file_nm )
		return;
	ptr = strrchr(file_nm, '.');

	if(ptr != NULL) {
		strcpy(file_ext, ++ptr);
		to_upper(file_ext);
	}
}
