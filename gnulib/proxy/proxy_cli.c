#include <stdio.h>
#include <stdlib.h>
#include <sys/un.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <errno.h>

#include "unp.h"
#include "proxy_cli.h"

#define DEBUG_PROXY_CLI
#define DEBUG_PROXY_CLI_JBSHELL

#ifdef 	DEBUG_PROXY_CLI_JBSHELL
#include "jbshell.h"
#endif

int proxy_restart = 0;

int open_ustream_client(char *unistr_path);
int open_ustream_server(char *unistr_path);

int open_ustream_server(char *unistr_path)
{
int                 sockfd;
int                 servlen, on = 1;
struct sockaddr_un  serv_addr;

	memset((char *)&serv_addr,0x00,sizeof(serv_addr));
	serv_addr.sun_family        = AF_UNIX;
	strcpy(serv_addr.sun_path,unistr_path);
	servlen = strlen(serv_addr.sun_path) + sizeof(serv_addr.sun_family);	

   	if((sockfd=Socket(AF_UNIX,SOCK_STREAM,0)) < 0)
	{
		fprintf(stderr,"Can't Create SERVER stream socket\n"); 
		return (-1);
	}
	Setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, (char *)&on, sizeof(on));
	Setsockopt(sockfd, SOL_SOCKET, SO_KEEPALIVE, (char *)&on, sizeof(on));

	Unlink(unistr_path);
	if(Bind(sockfd,(struct sockaddr *)&serv_addr,servlen) < 0)
	{
		fprintf(stderr,"SERVER Unix Stream socket Bind Error\n");
		close(sockfd);
		return(-2);
	}		

	Listen(sockfd,10);

	return(sockfd);
} 

int open_ustream_client(char * unistr_path)
{
struct sockaddr_un  serv_addr;
int                 sockfd, on;
int                 sverlen;

	memset((char *)&serv_addr,0x00,sizeof(serv_addr));

	serv_addr.sun_family        = AF_UNIX;
	strcpy(serv_addr.sun_path,unistr_path);
	sverlen = strlen(serv_addr.sun_path) + sizeof(serv_addr.sun_family);	

   	if((sockfd=Socket(AF_UNIX,SOCK_STREAM,0)) < 0)
	{
		fprintf(stderr,"Can't Create CLIENT stream socket\n");
		return (-1); 
	}
	on = 1;
	Setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, (char *)&on, sizeof(on));
	Setsockopt(sockfd, SOL_SOCKET, SO_KEEPALIVE, (char *)&on, sizeof(on));
	if(Connect(sockfd,(struct sockaddr *)&serv_addr,sizeof(serv_addr)) < 0){		
		fprintf(stderr,"Can't Connect CLIENT stream socket\n");
		Close(sockfd);
		return (-2);
	}
	return (sockfd);
} 

static void test_func()
{

}

FILE *proxy_popen(const char *str, const char *mode, int *ret_fd)
{
	int fd, recv_fd = 0, ret;
	FILE *fp;		
	char buff[PROXY_TMP_BUFF];
		
	PROXY_CMD proxy_cmd;
	PROXY_RET proxy_ret;

	if(str == NULL)
		return NULL;

	signal(SIGPIPE,SIG_IGN);
	
	memset(&proxy_cmd, 0x00, sizeof(PROXY_CMD));
	memset(&proxy_ret, 0x00, sizeof(PROXY_RET));
	memset(buff, 0x00, sizeof(buff));
	
	if(	mode[0] == 'r' || mode[0] == 'R')
		proxy_cmd.type = PROXY_TYPE_POPEN_RD;
	else if( mode[0] == 'a' || mode[0] == 'A')
		proxy_cmd.type = PROXY_TYPE_POPEN_RDWR;
	else
		proxy_cmd.type = PROXY_TYPE_POPEN_WR;
		
	strncpy(proxy_cmd.command, str, sizeof(proxy_cmd.command));
		
#ifdef DEBUG_PROXY_CLI
        printf("cmd type[%d] cmd[%s]\n", proxy_cmd.type, proxy_cmd.command);      
#endif    

	fd = open_ustream_client( UNIX_STREAM_PATH );
	if(fd <0)
		return NULL;
	
	ret = Writen(fd, &proxy_cmd, sizeof(PROXY_CMD));
	if(ret != sizeof(PROXY_CMD))
	{
		printf("Writen cmd err[%d]\n", ret);
		goto ret_null;
	}

	if( (ret = Readable_timeo(fd, 3)) <= 0)
	{	
		printf("Read_fd read timeout[%d]\n", ret);
		goto ret_null;
	}	
	ret = Read_fd(fd, buff, sizeof(buff), &recv_fd);
	if(ret <0)
	{
		printf("Read_fd ret err[%d]\n", ret);
		goto ret_null;
	}

	if(	proxy_cmd.type == PROXY_TYPE_POPEN_RD)
		fp = fdopen(recv_fd, "r");
	else
		fp = fdopen(recv_fd, "w");
	
	*ret_fd = fd;
	
#ifdef DEBUG_PROXY_CLI
	printf("fd[%d] pass_fd[%d] fp[0x%p]\n", fd, recv_fd, fp);
#endif		
		
	return fp;
	
ret_null:
	Close(fd);
	return NULL;
}


int proxy_pclose(FILE *fp, int fd, int timeout_sec)
{

	int ret;
	PROXY_RET proxy_ret;

#ifdef DEBUG_PROXY_CLI
	printf("fp[%p] fd[%d]\n", fp, fd);
#endif	
	
	if(!fp)
		return -1;

	if(fd<0)
		return -2;

	// shutdown 시키면 svr쪽 read wait가 풀린다.
	ret = Shutdown(fd, SHUT_WR);
	if(ret <0)	
	{
		ret = -3; goto close_and_ret;		
	}

	// proxy_ret 받기, 혹시 결과를 안주면, 타임아웃 처리
	if( (ret = Readable_timeo(fd, timeout_sec)) <= 0)
	{	
		printf("proxy_ret read timeout[%d]\n", ret);
		ret = -4; goto close_and_ret;
	}		 
	ret = Readn(fd, &proxy_ret, sizeof(PROXY_RET));
	if(ret != sizeof(PROXY_RET))
	{		
		ret = -5; goto close_and_ret;		
	}
	
#ifdef DEBUG_PROXY_CLI
	printf("proxy_ret tag[%d]ret[%d]\n", proxy_ret.tag, proxy_ret.ret);
#endif											

close_and_ret:
	
	if(fp)
		fclose(fp);

	if(fd>=0)			
		Close(fd);
	
	return ret;
}

void restart_proxy_svr(void)
{
	FILE *fp;
	int pid = 0;

	if( proxy_restart == 0 )
	{
		proxy_restart = 1;

		fp = fopen(PROXY_READY, "r");
		
		if( fp == NULL )
		{
			printf("Fail to proxy_svr restart\n");
		}
		else
		{
			if( fscanf(fp, "%d", &pid) < 0 )
			{
				fclose(fp);
				remove(PROXY_READY);				
				printf("Fail to proxy_svr restart\n");
			}
			else
			{
				fclose(fp);
				remove(PROXY_READY);				
				kill(pid, SIGKILL);

				printf("Try to proxy_svr restart\n");
			}
		}

		proxy_restart = 0;
	}
}

int is_proxy_alive(void)
{
	if( access(PROXY_READY, F_OK) == 0 )
		return 1;
	else
		return 0;
}

int proxy_system(const char *str, int recv_stdout, int timeout_sec)
{
	int fd, ret, recv_fd;
	char buff[PROXY_TMP_BUFF];
	PROXY_CMD proxy_cmd;
	PROXY_RET proxy_ret;
	int retry_flag;

retry_proxy_cmd:
	
	retry_flag = 0;
		
	if(str == NULL)
		return -1;
	
	memset(&proxy_cmd, 0x00, sizeof(PROXY_CMD));
	memset(&proxy_ret, 0x00, sizeof(PROXY_RET));
	memset(buff, 0x00, sizeof(buff));

	if(recv_stdout)	
		proxy_cmd.type = PROXY_TYPE_SYSTEM_RD;
	else
		proxy_cmd.type = PROXY_TYPE_SYSTEM;

	strncpy(proxy_cmd.command, str, sizeof(proxy_cmd.command));

#ifdef DEBUG_PROXY_CLI
        printf("cmd type[%d] cmd[%s]\n", proxy_cmd.type, proxy_cmd.command);      
#endif    

	while(1)
	{
		if (access(PROXY_READY, F_OK) == 0)
		{
			break;
		}
		else
		{
			printf("PROXY_READY waiting\n");
			sleep(1);
		}
	}
		
	fd = open_ustream_client( UNIX_STREAM_PATH );
	if(fd <0)
		return -2;
	
	ret = Writen(fd, &proxy_cmd, sizeof(PROXY_CMD));
	if(ret != sizeof(PROXY_CMD))
	{
		printf("write cmd err[%d]\n", ret);
		ret = -3; goto close_and_ret;
	}

	if(recv_stdout)
	{		
		if( (ret = Readable_timeo(fd, 3)) <= 0)
		{	
			printf("Read_fd read timeout[%d]\n", ret);	
			restart_proxy_svr();
			retry_flag = 1;			
			ret = -4; goto close_and_ret;
		}				
		ret = Read_fd(fd, buff, sizeof(buff), &recv_fd);
		if(ret <0)
		{
			if( is_proxy_alive() == 0 )
			{
				printf("Read_fd ret err[%d]  ==> reason [proxy restart], retry!!\n", ret);
				retry_flag = 1;
			}
			else
			{
				printf("Read_fd ret err[%d]\n", ret);
			}
			
			ret = -5; goto close_and_ret;			
		}else{
			char linebuff[256];
			memset(linebuff, 0x00, sizeof(linebuff));
			
			while( Readline(recv_fd, linebuff, sizeof(linebuff) ) >0)		    	
		    	printf("%s", (ret>0) ? linebuff : "");
		    
		    Close(recv_fd);
		}
	}
	
	// shutdown 하면 svr쪽 read wait가 풀리면서
	// proxy_ret를 던져 준다.
	Shutdown(fd, SHUT_WR);
	if( (ret = Readable_timeo(fd, timeout_sec)) <= 0)
	{	
		printf("proxy_ret read timeout[%d]\n", ret);
		ret = -6; goto close_and_ret;
	}	
	ret = Readn(fd, &proxy_ret, sizeof(PROXY_RET));
	if(ret != sizeof(PROXY_RET))
	{
		printf("read ret err[%d]\n", ret);
		ret = -7; goto close_and_ret;
	}	

	ret = 0;
	
#ifdef DEBUG_PROXY_CLI
	printf("proxy_ret tag[%d]ret[%d]\n", proxy_ret.tag, proxy_ret.ret);
#endif											

close_and_ret:
		
	Close(fd);

	if(retry_flag)
	{
		goto retry_proxy_cmd;
	}
	
	return ret;
}
/******************************************************************************/

#ifdef DEBUG_PROXY_CLI_JBSHELL

FILE *popen_fp = NULL;
int popen_fd;

static char popen_close_help[] = "popen_close";
static int popen_close(int argc, char **argv){
	
	int ret;	
	ret = proxy_pclose( popen_fp, popen_fd, WAIT_INFINITE);
		
	return 0;
}
__commandlist(popen_close,"cl",popen_close_help,popen_close_help);


static char popen_write_help[] = "popen_write";
static int popen_write(int argc, char **argv){
	int ret = 0;
			
	ret = fputs("hi\n", popen_fp);
	printf("aaa [0x%p] ret[%d]\n", popen_fp, ret);

	if(ret > 0)
		fflush(popen_fp);
	else
		err_ret("fputs error");
	
	return 0;
}
__commandlist(popen_write,"wr",popen_write_help,popen_write_help);

static char popen_wc_help[] = "popen_wc";
static int popen_wc(int argc, char **argv){	

	popen_fp = proxy_popen("wc", "w", &popen_fd);
	return 0;
}
__commandlist(popen_wc,"wc",popen_wc_help,popen_wc_help);


static char monitor_help[] = "dvr monitor infomation";
static int monitor(int argc, char **argv){
		
	proxy_system("cat /proc/meminfo" ,0 ,WAIT_INFINITE);
	
	return 0;
}
__commandlist(monitor,"monitor","dvr monitor infomation",monitor_help);

//static char monitor_help[] = "dvr monitor infomation";
static int monitor2(int argc, char **argv){
		
	proxy_system("ps -aux | grep choissi" ,1 ,WAIT_INFINITE);
	
	return 0;
}
__commandlist(monitor2,"monitor2","dvr monitor infomation",monitor_help);

#endif
