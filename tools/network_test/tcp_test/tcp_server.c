#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>

#define NON_CACHABLE_MODE	0
#define HIGH_MEM_ADDR	(62*1024*1024)
char *nc_mem;

#define MAXPENDING 5
#define RCVBUFSIZE (1400)

void DieWithError(char *errorMessage)
{
	perror(errorMessage);
	exit(1);
}

void HandleTCPClient(int clntSocket)
{
	char echoBuffer[RCVBUFSIZE];
	int recvMsgSize;
	recvMsgSize = RCVBUFSIZE;
	while(1)
	{
#if NON_CACHABLE_MODE	
		if(send(clntSocket, nc_mem, recvMsgSize, 0) != recvMsgSize)
			DieWithError("send() failed");
#else
		if(send(clntSocket, echoBuffer, recvMsgSize, 0) != recvMsgSize)
			DieWithError("send() failed");
#endif
	}
#if 0
	if((recvMsgSize = recv(clntSocket, echoBuffer, RCVBUFSIZE, 0)) < 0)
		DieWithError("recv() failed");

	while(recvMsgSize > 0)
	{
		if(send(clntSocket, echoBuffer, recvMsgSize, 0) != recvMsgSize)
			DieWithError("send() failed");

		if((recvMsgSize = recv(clntSocket, echoBuffer, RCVBUFSIZE, 0)) < 0)
			DieWithError("recv() failed");
	}
#endif

	close(clntSocket);
}


int main(int argc, char * argv[])
{
	int servSock;
	int clntSock;
	struct sockaddr_in echoServAddr;
	struct sockaddr_in echoClntAddr;
	unsigned short echoServPort;
	unsigned int clntLen;
	int fp;

	if(argc != 2)
	{
		fprintf(stderr, "Usage: %s <Server Port\n", argv[0]);
		exit(1);
	}

#if NON_CACHABLE_MODE	
	printf("non-cachable mode\n");
	if((fp=open("/dev/mem", O_RDWR)) < 0) {
		printf("Error opening /dev/mem\n");
		exit(1);
	}
	nc_mem = (char *)mmap(0, RCVBUFSIZE, PROT_READ | PROT_WRITE, MAP_FILE | MAP_SHARED, fp, HIGH_MEM_ADDR);
#endif	

	
	echoServPort = atoi(argv[1]);

	if((servSock = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP)) < 0)
		DieWithError("socket() failed");

	memset(&echoServAddr, 0, sizeof(echoServAddr));
	echoServAddr.sin_family = AF_INET;
	echoServAddr.sin_addr.s_addr = htonl(INADDR_ANY);
	echoServAddr.sin_port = htons(echoServPort);

	if(bind(servSock, (struct sockaddr *)&echoServAddr,sizeof(echoServAddr)) < 0)
		DieWithError("bind() failed");

	if(listen(servSock, MAXPENDING) < 0)
		DieWithError("listen() failed");

	for(;;)
	{
		clntLen = sizeof(echoClntAddr);

		if((clntSock = accept(servSock, (struct sockaddr *)&echoClntAddr, &clntLen)) < 0)
			DieWithError("accept() failed");

		printf("Handling client %s\n", inet_ntoa(echoClntAddr.sin_addr));
		HandleTCPClient(clntSock);
	}
#if NON_CACHABLE_MODE	
	munmap(0, RCVBUFSIZE);
#endif
}
