#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <time.h>

#define TEST_PORT	4100
#define MAX_BUF_LEN	1000

int main(int argc, char * argv[])
{
	int sock;
	struct sockaddr_in servAddr;
	struct sockaddr_in clntAddr;
	char buf[MAX_BUF_LEN];
	int addr_len, numbytes, cnt =0;
	time_t t0, t1;
	double dt;

	sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if(sock < 0)
	{
		printf("can't create socket\n");
		return -1;
	}
	memset(&servAddr, 0, sizeof(servAddr));

	servAddr.sin_family = AF_INET;
	servAddr.sin_port = htons(TEST_PORT);
	servAddr.sin_addr.s_addr = INADDR_ANY;
	bzero(&(servAddr.sin_zero), 8);

        if (bind(sock, (struct sockaddr *)&servAddr, sizeof(struct sockaddr)) \
                                                                       == -1) {
            perror("bind");
            exit(1);
        }

	addr_len = sizeof(struct sockaddr);
	numbytes = 0;
	
	time(&t0);
	while(1)
	{
		
		if ((numbytes+=recvfrom(sock, buf, MAX_BUF_LEN, 0, \
				   (struct sockaddr *)&clntAddr, &addr_len)) == -1) {
		    perror("recvfrom");
		    exit(1);
		}
		++cnt;
		time(&t1);
		if( (dt = difftime(t1,t0)) > 10)
		{
			printf("got packet from %s, %.1f MB/sec cnt[%d]\n",inet_ntoa(clntAddr.sin_addr), numbytes/dt/1000000, cnt);
			numbytes = 0;
			cnt = 0;
			time(&t0);
		}
		
	}

	 close(sock);
	

	if(bind(sock, (struct sockaddr *)&servAddr, sizeof(servAddr))<0)
	{
		close(sock);
		return -1;
	}
}
