/* set tabspace4 */
/*******************************************************************************
*  (c) COPYRIGHT 2010 ITXSecurity                                              *
*  ALL RIGHT RESERVED                                                          *
*                                                                              *
********************************************************************************

DESCRIPTION:
................................................................................

REVISION HISTORY:

Date       Name           Description
__________ ______________ ______________________________________________________
05/23/2011 DongUk Park    Created.
*/
#ifndef _NFEDMA_DRV_H_
#define _NFEDMA_DRV_H_
/**
 * @lch: parameter RAM slot being configured
 * @dest_port: not used
 * @dest_amode: INCR, except in very rare cases
 * @dest_start: physical address of destination (memory, controller FIFO, etc)
 * @dst_ei: byte offset between destination arrays in a frame
 * @dst_fi: byte offset between destination frames in a block
 * TODO
 * . dest_port is ignored
 */
typedef struct NFEdmaDstParam {
    int dest_port;
    int dest_amode;
    unsigned long dest_start;
    int dst_ei;
    int dst_fi;
}NFEdmaDstParam;


/**
 * @lch: parameter RAM slot being configured
 * @src_port: not used
 * @src_amode: INCR, except in very rare cases
 * @src_start: physical address of destination (memory, controller FIFO, etc)
 * @src_ei: byte offset between destination arrays in a frame
 * @src_fi: byte offset between destination frames in a block
 * . src_port is ignored
 */
typedef struct NFEdmaSrcParam {
    int src_port;
    int src_amode;
    unsigned long src_start;
    int src_ei;
    int src_fi;
}NFEdmaSrcParam;

/**
 * @lch: parameter RAM slot being configured
 * @data_type: how many bytes per array (at least one)
 * @elem_count: how many arrays per frame (at least one)
 * @frame_count: how many frames per block (at least one)
 * @sync_mode: ASYNC or ABSYNC
 * @dma_trigger: device id (not used)
 * @src_or_dst_synch: not used
 */
typedef struct NFEdmaTransferParam {
    int acnt;
    int bcnt;
    int ccnt;
    int sync_mode;
    int dma_trigger;
    int src_or_dst_synch;
}NFEdmaTransferParam;


typedef struct NFEdmaRequestParam {
    int dev_id;         //in
    char dev_name[16];  //in
}NFEdmaRequestParam;

typedef struct NFEdmaStartParam {
    unsigned int src_cache_flush_size;
    unsigned int dst_cache_flush_size;
}NFEdmaStartParam;



#define	NFEDMA_IOCTL_MAGIC		'e'
#define	NFEDMA_IOCTL_MAXNR		7

/** keypad ioctl **/
#define	NFEDMA_REQUEST_DMA			_IOW(NFEDMA_IOCTL_MAGIC,	0,	NFEdmaRequestParam)
#define	NFEDMA_SET_SRC_PARAM		_IOW(NFEDMA_IOCTL_MAGIC,	1,	NFEdmaSrcParam)
#define	NFEDMA_SET_DST_PARAM		_IOW(NFEDMA_IOCTL_MAGIC,	2,	NFEdmaDstParam)
#define	NFEDMA_SET_TRANSFER_PARAM	_IOW(NFEDMA_IOCTL_MAGIC,	3,	NFEdmaTransferParam)
#define	NFEDMA_START_DMA			_IOW(NFEDMA_IOCTL_MAGIC,	4,  NFEdmaStartParam)
#define	NFEDMA_STOP_DMA			    _IO(NFEDMA_IOCTL_MAGIC,	5)
#define	NFEDMA_FREE_DMA		        _IO(NFEDMA_IOCTL_MAGIC,	6)	


#endif
