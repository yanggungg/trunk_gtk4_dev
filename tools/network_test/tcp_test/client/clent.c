#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define RCVBUFSIZE (32*1024)
void DieWithError(char *errorMessage)
{
	perror(errorMessage);
	exit(1);
}


struct timespec start; 	     
struct timespec end;
float delta;

static int render_cnt = 0;

int main(int argc, char *argv[])
{
	int sock;
	struct sockaddr_in echoServAddr;
	unsigned short echoServPort;
	char * servIP;
	char echoBuffer[RCVBUFSIZE];
	int bytesRcvd, totalBytesRcvd;
	int recv_size = 1400;
	int cnt_recv = 0, cnt_1448 =0;
	if((argc < 3) )
	{
		fprintf(stderr, "Usage: %s <Server IP>  [<Echo Port>]\n", argv[0]);
		exit(1);
	}

	servIP = argv[1];

	if(argc > 2)
		echoServPort = atoi(argv[2]);
	else
		echoServPort = 6100;

	if(argc > 3 )
		recv_size = atoi(argv[3]);

	printf("recv_size [%d]\n", recv_size );

	if((sock = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP)) < 0)
		DieWithError("socket() failed");

	memset(&echoServAddr, 0, sizeof(echoServAddr));
	echoServAddr.sin_family = AF_INET;
	echoServAddr.sin_addr.s_addr = inet_addr(servIP);
	echoServAddr.sin_port = htons(echoServPort);

	if(connect(sock, (struct sockaddr *)&echoServAddr, sizeof(echoServAddr)) < 0)
		DieWithError("connect() failed");
	
//	init_timer();
	
	totalBytesRcvd = 0;
    clock_gettime(CLOCK_REALTIME, &start);
	while(1)
	{
		if((bytesRcvd = recv(sock, echoBuffer, recv_size , 0)) <= 0)
			DieWithError("recv() failed or connection closed prematurely");

		if( bytesRcvd != recv_size ){
		
			if( bytesRcvd != 1448 ) {
				printf("diff recv[%d]\n", bytesRcvd);
			}else  {
				++cnt_1448;
			}

		}else{
			++cnt_recv;
		}
#if 0
		if( bytesRcvd < 1500)
			usleep(1);
#endif
		totalBytesRcvd += bytesRcvd;
		if(totalBytesRcvd > 10*1024*1024)
		{
            clock_gettime(CLOCK_REALTIME, &end);
            delta = (end.tv_sec - start.tv_sec)*1000.0 
                  + (end.tv_nsec - start.tv_nsec)/1.0e6;

			printf("transfer rate %fMB/sec cnt[%d] 1448[%d] \n", totalBytesRcvd/delta*1000/1024/1024, cnt_recv, cnt_1448);
			totalBytesRcvd = 0;
			cnt_recv =  cnt_1448 = 0;
            clock_gettime(CLOCK_REALTIME, &start);

		}
	}

	printf("\n");

	close(sock);
	exit(0);
}
