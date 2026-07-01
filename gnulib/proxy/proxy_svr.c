#include <stdio.h>
#include <stdlib.h>
#include <sys/un.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <errno.h>

#include "unp.h"
#include "proxy_cli.h"

#define DEBUG_PROXY_SVR

static const char *pname = NULL;

void sig_chld(int signo)
{
	pid_t   pid;
	int             stat;
	
	while ( (pid = waitpid(-1, &stat, WNOHANG)) > 0) {
		printf("%s child %d terminated\n", pname, pid);
	}
	return;
}

int	process_client( int conn_fd )
{
	int rtn;
	
	char buff[PROXY_TMP_BUFF];
	PROXY_CMD	proxy_cmd;
	PROXY_RET	proxy_ret;

	FILE	*fp;		
	int		pipe_fd = 0; 
	
	memset(&proxy_cmd, 0x00, sizeof(PROXY_CMD));
	memset(&proxy_ret, 0x00, sizeof(PROXY_RET));
	memset(buff, 0x00, sizeof(buff));
		
	rtn = Readn(conn_fd, &proxy_cmd, sizeof(PROXY_CMD));	
	if(rtn != sizeof(PROXY_CMD))
		return -1;

#ifdef DEBUG_PROXY_SVR	
	printf("cmd type[%d] cmd[%s]\n", proxy_cmd.type, proxy_cmd.command);	
#endif	
	if(proxy_cmd.type == PROXY_TYPE_SYSTEM){		
			
		proxy_ret.ret = system(proxy_cmd.command);
			
	}else if(proxy_cmd.type == PROXY_TYPE_SYSTEM_RD 
		|| proxy_cmd.type == PROXY_TYPE_POPEN_RD ){		
		
		fp = popen(proxy_cmd.command, "r");
		
		if(fp==NULL) {
			proxy_ret.ret = -1;
		}else{			
			pipe_fd = fileno(fp); 

			memset(buff, 0xbb, sizeof(buff));

			Write_fd(conn_fd, buff, sizeof(buff), pipe_fd );
			
			// wait for client read complete
			while( Readn( conn_fd, buff, sizeof(buff) ) >0);

			//Close(pipe_fd);			
			pclose(fp);			
			proxy_ret.ret = 0;						
		}		
		
	}else if(proxy_cmd.type == PROXY_TYPE_POPEN_WR 
				|| proxy_cmd.type == PROXY_TYPE_POPEN_RDWR ) {

		if( proxy_cmd.type == PROXY_TYPE_POPEN_RDWR )
		{
			char cmd_buff[512+16];			

			snprintf(cmd_buff, sizeof(cmd_buff), proxy_cmd.command, conn_fd);			
#ifdef DEBUG_PROXY_SVR	
	printf("cmd_buff[%s]\n", cmd_buff);
#endif	
			fp = popen(cmd_buff, "w");			
		}
		else			
			fp = popen(proxy_cmd.command, "w");
			
		if(fp==NULL) {
			proxy_ret.ret = -1;
		}else{
			pipe_fd = fileno(fp); 

			memset(buff, 0xaa, sizeof(buff));

			Write_fd(conn_fd, buff, sizeof(buff), pipe_fd );
						
			// wait for client write complete
			while( Readn( conn_fd, buff, sizeof(buff)) >0);
						
			//Close(pipe_fd);
			pclose(fp);			
			proxy_ret.ret = 0;
		}
	}
	else
	{
		proxy_ret.ret = -1;
	}
			
	rtn = Writen(conn_fd, &proxy_ret, sizeof(PROXY_RET));	
	if(rtn != sizeof(PROXY_RET))
		return -2;	
		
	return 0;
}

void create_proxy_ready(void)
{
	FILE *fp;
	int pid;

	fp = fopen(PROXY_READY, "w");

	if( fp == NULL )
	{
		printf("Fail to PROXY_READY\n");
	}
	else
	{
		pid = getpid();

		fprintf(fp, "%d", pid);
		fclose(fp);
		
		printf("Success to PROXY_READY\n");
	}
}

int
main(int argc, char **argv)
{
	int					listen_fd, conn_fd;
	pid_t				childpid;
	socklen_t			clilen;
	struct sockaddr_in	cliaddr;

	pname = argv[0];
	printf("%s start!! [%s]\n", pname, UNIX_STREAM_PATH);


	listen_fd = open_ustream_server(UNIX_STREAM_PATH);
	if(listen_fd<0)
	{
		err_sys("open_ustream_server error");
	}
	Signal(SIGCHLD, sig_chld);
	Signal(SIGPIPE, SIG_IGN);
				
	printf("%s listen_fd[%d]\n", pname, listen_fd);

	create_proxy_ready();
			
	for ( ; ; ) {
		clilen = sizeof(cliaddr);
		if ( (conn_fd = Accept(listen_fd, (SA *) &cliaddr, &clilen)) < 0) {
			if (errno == EINTR)
			 	continue;						/* back to for() */
			else
				err_sys("accept error");
		}
		
		printf("%s conn_fd[%d]\n", pname, conn_fd);
		
		if ( (childpid = Fork()) == 0) {		/* child process */
			Close(listen_fd);					/* close listening socket */
			process_client(conn_fd);				/* process the request */
			Close(conn_fd);
			exit(0);
		}
		Close(conn_fd);							/* parent closes connected socket */
	}
}
