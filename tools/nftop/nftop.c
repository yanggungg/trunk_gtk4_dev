#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <fcntl.h>

#define NFTOP_CALIBRATE_FILENAME	".nftop"
#define TOP_SEC	13
#define BTM_SEC 3

typedef unsigned long long u64;

void help()
{
	printf("useage : nftop [<options>]\n");
	printf(" -c calibrate tick of time\n");
	
}

int main(int argc, char **argv)
{
	struct timeval curr_time;
	struct timeval save_time;	
	
	volatile u64 	diff = 0, sum_diff = 0;

	int 	opt;
	int		calibrate = 0;
	int		tick_of_sec = 0;
	
	timerclear(&curr_time);
	timerclear(&save_time);

	while((opt = getopt(argc, argv, "hc")) != -1) 
	{
		switch(opt) 
        { 
			case 'c':
				calibrate = 1;
				break;
			case 'h':
				help();
				exit(0);
				break;				
        }
	} 
		

	if(!calibrate)	
	{
		FILE *fp;
		int ret;
			
	    if( (fp = fopen( NFTOP_CALIBRATE_FILENAME , "r")) == NULL)
	    {
	
	    }else{
	    	ret = fscanf( fp, "%d\n", &tick_of_sec);
	    	printf("%d %d\n", ret, tick_of_sec);
	    	if (ret == 1 && tick_of_sec >  0)
	    	{
	
	    	}else{
	    		printf("%s read error, force calibrating mode\n", NFTOP_CALIBRATE_FILENAME );
	    		calibrate = 1;
	    	}
	    	fclose(fp);	    	
	    }
	}


	if(calibrate)				
		printf("calibrate mode\n");
	else
		printf("tick of sec[%d]\n", tick_of_sec);
		
	gettimeofday(&save_time, NULL);		
	while(1)
	{						
		++diff;
		sleep(0);
		gettimeofday(&curr_time, NULL);

		if( save_time.tv_sec != curr_time.tv_sec )
		{			
			printf("[%0.2f] [%llu]\n", ((double)diff/(double)tick_of_sec), diff );
			if( calibrate )
			{
				if(calibrate>TOP_SEC)
				{
					char	buff[1024];
					int		tick = sum_diff/(TOP_SEC-BTM_SEC);
					printf("sum_diff [%llu]\n", sum_diff);
					printf("tick per sec [%d]\n", tick);
					
					snprintf(buff, sizeof(buff), "echo %d > .nftop", tick);
					system(buff);
					exit(1);								
				}
				else if(calibrate>BTM_SEC)
				{	
					sum_diff += diff;			
					printf("sum[%llu]\n", sum_diff);				
				}			
				++calibrate;
			}			
			diff = 0;
			save_time = curr_time;
		}				
	}
}
