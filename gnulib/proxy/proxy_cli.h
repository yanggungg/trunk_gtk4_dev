#ifndef _PROXY_CLI_H_
#define _PROXY_CLI_H_

//#define UNIX_STREAM_PATH "/NFDVR/.proxy_ustream"
#define UNIX_STREAM_PATH ".proxy_ustream"
#define PROXY_READY		"/tmp/.proxy_ready"

#define PROXY_TMP_BUFF (1024)

typedef enum _PROXY_TYPE_E
{
	PROXY_TYPE_SYSTEM,
	PROXY_TYPE_SYSTEM_RD,
	PROXY_TYPE_POPEN_RD,
	PROXY_TYPE_POPEN_WR,
	PROXY_TYPE_POPEN_RDWR
} PROXY_TYPE_E;


typedef struct _PROXY_CMD
{
	PROXY_TYPE_E	type;	
	int		tag;
	char	command[512];
} PROXY_CMD;

typedef struct _PROXY_RET
{
	int		tag;	
	int		ret;
} PROXY_RET;

#define WAIT_INFINITE		(0)

int proxy_system(const char *str, int mode, int timeout_sec);
FILE *proxy_popen(const char *command, const char *mode, int *fd);
int proxy_pclose(FILE *fp, int fd, int timeout_sec);

int open_ustream_client(char *unistr_path);
int open_ustream_server(char *unistr_path);

/*
unp;
ssize_t Read_fd(int fd, void *ptr, size_t nbytes, int *recvfd);
ssize_t Write_fd(int fd, void *ptr, size_t nbytes, int sendfd);
*/
#endif
