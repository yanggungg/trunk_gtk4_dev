#include <stdio.h> 
#include <stdlib.h> 
#include <errno.h> 
#include <string.h> 
#include <sys/types.h> 
#include <netinet/in.h> 
#include <netdb.h> 
#include <sys/socket.h> 
#include <sys/wait.h> 
#include <time.h>

#define MYPORT 4100    /* the port users will be connecting to */
#define MAX_BUF_LEN (64000)

int main(int argc, char *argv[])
{
	int sockfd;
	struct sockaddr_in their_addr; /* connector's address information */
	struct hostent *he;
	int numbytes = 0, i = 0;
	int size = 1000;
        time_t t0, t1;
		        double dt;

	char buf[MAX_BUF_LEN];

	if (argc < 2) {
		fprintf(stderr,"usage: talker hostname\n");
		exit(1);
	}

	if(argc <3 )
		size = 1000;
	else
		size = atoi( argv[2] );

	
	printf("pack size[%d]\n", size);

	if ((he=gethostbyname(argv[1])) == NULL) {  /* get the host info */
		herror("gethostbyname");
		exit(1);
	}

	if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) == -1) {
		perror("socket");
		exit(1);
	}

	their_addr.sin_family = AF_INET;      /* host byte order */
	their_addr.sin_port = htons(MYPORT);  /* short, network byte order */
	their_addr.sin_addr = *((struct in_addr *)he->h_addr);
	bzero(&(their_addr.sin_zero), 8);     /* zero the rest of the struct */

	i = 0;
    time(&t0);

	while(1)
	{

		if ((numbytes=sendto(sockfd, buf, size, 0, \
			(struct sockaddr *)&their_addr, sizeof(struct sockaddr))) == -1) {
			perror("sendto");
			exit(1);
		}

		++i;
		time(&t1);
		if( (dt = difftime(t1,t0)) > 10)
		{
			printf("%.1f MB/sec cnt %d\n", (i*size)/1024/1024/10.0, i );
			time(&t0);
			i=0;
		}

	}
	printf("sent %d bytes to %s\n",numbytes,inet_ntoa(their_addr.sin_addr));


	close(sockfd);

	return 0;
}

