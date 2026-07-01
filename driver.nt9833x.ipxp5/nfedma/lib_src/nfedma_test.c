/*******************************************************************************
*  (c) COPYRIGHT 2011 Intellix                                                 *
*  ALL RIGHT RESERVED                                                          *
*                                                                              *
********************************************************************************

REVISION HISTORY:

Date       Name           Description
__________ ______________ ______________________________________________________
05/17/2011 DongUk Park    Created.

................................................................................

DESCRIPTION:

................................................................................
*/
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <time.h>
#include "nfedma.h"

#define SRC_PHY_ADDR    0x8e000000
#define DST_PHY_ADDR    0x8f000000
#define BUF_SIZE        (1920*1080*4)

static struct timespec start;
static struct timespec end;
static double delta;

volatile char src_addr2[1024] = {0,};
volatile char dst_addr2[1024] = {0,};

int main()
{
    volatile char *src_addr;
    volatile char *dst_addr;
    int fd;
    int fd_edma;
    int i;
        
    printf("edma test\n");

    fd_edma = nfedma_new(-1);
    if(fd_edma < 0)
    {
        printf("cannot open edma\n");
        return -1;
    }


    fd = open("/dev/mem", O_RDWR);
    if(fd == -1)
    {
        printf("failed to open /dev/mem\n");
        return -1;
    }

    src_addr = mmap(NULL, BUF_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, SRC_PHY_ADDR);
    dst_addr = mmap(NULL, BUF_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, DST_PHY_ADDR);

    for(i=0; i<32; i++)
    {
        printf("init: %d\n", dst_addr[i]);
    }
    for(i=0; i<32; i++)
    {
        src_addr[i] = i;
        dst_addr[i] = 0;
    }


    /* profile result */
    

    clock_gettime(CLOCK_REALTIME, &start);
    for(i=0;i<1000000;i++)
    {
#if 1
        nfedma_set_transfer_param(fd_edma, 32, 1, 1, ASYNC);
        nfedma_set_src_param(fd_edma, INCR, SRC_PHY_ADDR, 32, 1);
        nfedma_set_dest_param(fd_edma, INCR, DST_PHY_ADDR, 32, 1);
#else
        nfedma_set_transfer_param(fd_edma, 128, 1920*3/128, 4, ABSYNC);
        nfedma_set_src_param(fd_edma, INCR, SRC_PHY_ADDR, 128, 1920*3);
        nfedma_set_dest_param(fd_edma, INCR, DST_PHY_ADDR, 128, 1920*3);
#endif
       // nfedma_copy(fd_edma, 0, 0);
        nfedma_copy(fd_edma, 1920*3*4, 1920*3*4);
    }
    clock_gettime(CLOCK_REALTIME, &end);
    delta = (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_nsec - start.tv_nsec)/1.0e6;
    printf("EDMA: total: %fmsec:: %dMB/sec\n", delta, (unsigned int)(1920*4*1000000/(unsigned int)delta*1000/1024/1024));
    

    clock_gettime(CLOCK_REALTIME, &start);
    for(i=0;i<10000;i++)
    {
 //       memcpy(dst_addr, src_addr, 1024);
        memcpy(dst_addr, src_addr2, 1024);
    }
    clock_gettime(CLOCK_REALTIME, &end);
    delta = (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_nsec - start.tv_nsec)/1.0e6;
    printf("CPU: total: %fmsec:: %dMB/sec\n", delta, (unsigned int)(4096/4*10000/delta*1000/1024/1024));

    for(i=0; i<32; i++)
    {
        printf("%d\n", dst_addr[i]);
    }

    munmap((void *)src_addr, BUF_SIZE);
    munmap((void *)dst_addr, BUF_SIZE);
    
    nfedma_cleanup(fd_edma);
    close(fd);
    return 0;
}
