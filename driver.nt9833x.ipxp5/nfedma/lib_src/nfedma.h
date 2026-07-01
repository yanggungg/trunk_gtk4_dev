#ifndef _NFEDMA_H_
#define _NFEDMA_H_

/*see kernel - arch/hardware/edma.h*/
enum address_mode
{
    FIFO = 0,
    INCR = 1
};

enum sync_dimension
{
    ASYNC = 0,
    ABSYNC = 1
};



/*edma_chan: -1 = free alloc */
int nfedma_new(int edma_chan);
void nfedma_cleanup(int fd);

/**
 * @src_amode: INCR, except in very rare cases
 * @src_start: physical address of destination (memory, controller FIFO, etc)
 * @src_ei: byte offset between destination arrays in a frame
 * @src_fi: byte offset between destination frames in a block
 */
int nfedma_set_src_param(int fd, int src_amode, unsigned long src_start, int src_ei, int src_fi);

/**
 * @dest_amode: INCR, except in very rare cases
 * @dest_start: physical address of destination (memory, controller FIFO, etc)
 * @dst_ei: byte offset between destination arrays in a frame
 * @dst_fi: byte offset between destination frames in a block
 */
int nfedma_set_dest_param(int fd, int dest_amode, unsigned long dest_start, int dst_ei, int dst_fi);

/**
 * @data_type: how many bytes per array (at least one)  (0: 1byte, 1:2byte 2:4byte)
 * @elem_count: how many arrays per frame (at least one) (BCNT)
 * @frame_count: how many frames per block (at least one) (CCNT)
 * @sync_mode: ASYNC or ABSYNC
 */
int nfedma_set_transfer_param(int fd, int acnt, int bcnt, int ccnt, int sync_mode);

/*blocking API*/
int nfedma_copy(int fd, unsigned int src_cache_flush_size, unsigned int dst_cache_flush_size);
int nfedma_stop(int fd);

#endif
