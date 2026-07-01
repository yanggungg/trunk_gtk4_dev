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
/*
 * nfedma.c
 * 
 */ 
#include <stdio.h>		// always include stdio.h
#include <stdlib.h>		// always include stdlib.h
#include <string.h>             // defines memset and memcpy methods
#include <fcntl.h>		// defines open, read, write methods
#include <unistd.h>		// defines close and sleep methods
#include <sys/mman.h>		// defines mmap method
#include <sys/ioctl.h>		// defines ioctl method

#include <asm/types.h>          
#include "nfedma.h"
#include "../nfedma_drv.h"

#define NFEDMA_DEV	"/dev/nfedma"

/*
 * return: edma id (0: fail)
 */
int nfedma_new(int edma_chan)
{
    int fd;
    NFEdmaRequestParam param;
    
	if((fd = open(NFEDMA_DEV, O_RDONLY)) == -1) 
    {
		printf("Cannot open %s\n", NFEDMA_DEV);
		goto fail;
	}

    param.dev_id = edma_chan;
    sprintf(param.dev_name, "edma%d", fd);

	if(ioctl(fd, NFEDMA_REQUEST_DMA, &param) == -1) 
    {
		printf("NFEDMA: request fail\n");
        close(fd);
		goto fail;
	}

	return fd;
fail:
	return 0;
}   

void nfedma_cleanup(int fd)
{
	if(ioctl(fd, NFEDMA_FREE_DMA, NULL) == -1) 
    {
		printf("NFEDMA: edma free fail\n");
        close(fd);
	}
}

int nfedma_set_src_param(int fd, int src_amode, unsigned long src_start, int src_ei, int src_fi)
{
    NFEdmaSrcParam param;
    
    param.src_amode = src_amode;
    param.src_start = src_start;
    param.src_ei = src_ei;
    param.src_fi = src_fi;

	if(ioctl(fd, NFEDMA_SET_SRC_PARAM, &param) < 0) 
    {
		printf("NFEDMA: set src param fail\n");
        return -1;
	}

    return 0;
}

int nfedma_set_dest_param(int fd, int dest_amode, unsigned long dest_start, int dst_ei, int dst_fi)
{
    NFEdmaDstParam param;
    
    param.dest_amode = dest_amode;
    param.dest_start = dest_start;
    param.dst_ei = dst_ei;
    param.dst_fi = dst_fi;
    

	if(ioctl(fd, NFEDMA_SET_DST_PARAM, &param) < 0) 
    {
		printf("NFEDMA: set dst param fail\n");
        return -1;
	}
    
    return 0;
}

int nfedma_set_transfer_param(int fd, int acnt, int bcnt, int ccnt, int sync_mode)
{
    NFEdmaTransferParam param;

    param.acnt = acnt;
    param.bcnt = bcnt;
    param.ccnt = ccnt;
    param.sync_mode = sync_mode;

	if(ioctl(fd, NFEDMA_SET_TRANSFER_PARAM, &param) == -1) 
    {
		printf("NFEDMA: set transfer param fail\n");
        return -1;
	}

    return 0;
}

int nfedma_copy(int fd, unsigned int src_cache_flush_size, unsigned int dst_cache_flush_size)
{
    unsigned int flag = 0;
    NFEdmaStartParam param;

    param.src_cache_flush_size = src_cache_flush_size;
    param.dst_cache_flush_size = dst_cache_flush_size;
    
	if(ioctl(fd, NFEDMA_START_DMA, &param) == -1) 
    {
		printf("NFEDMA: edma copy fail\n");
        return -1;
	}
    return 0;
}

int nfedma_stop(int fd)
{
	if(ioctl(fd, NFEDMA_STOP_DMA, NULL) == -1) 
    {
		printf("NFEDMA: edma copy fail\n");
        return -1;
	}
    return 0;
}
