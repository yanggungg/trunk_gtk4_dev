/* set tabspace4 */
#ifndef __KERNEL__
#  define __KERNEL__
#endif

#define SD_DMA_ENABLE
#define DELAY_READ
//#define DPSCOMM_DEBUG
//#define DEBUG_NOCPY
/** ********************************************************************* **
 ** includes
 ** ********************************************************************* **/

#include <linux/config.h>
#include <linux/module.h>
#include <linux/version.h>
/* DEBUG check shall be made before kernel.h or device.h is included */
#ifdef CONFIG_MMC_DEBUG
#define DEBUG
#endif

#include <asm/arch/edma.h>

#include <asm/io.h>
#include <asm/irq.h>
#include <asm/hardware.h>
#include <asm/hardware/clock.h>
#include <asm/arch/irqs.h>
#include <asm/arch/hardware.h>
#include <asm/arch/edma.h> 
#include <asm/arch/gpio.h>

#include <asm/bitops.h>
#include <asm/system.h>
#include <asm/uaccess.h>
#include <asm/memory.h>

#include <linux/tty.h>
#include <linux/ioport.h>
#include <linux/init.h>
#include <linux/console.h>
#include <linux/device.h>
#include <linux/delay.h>
#include <linux/dma-mapping.h>
#include <linux/interrupt.h>
#include <linux/sched.h>	
#include <linux/mmc/host.h>
#include <linux/mmc/card.h>
#include <linux/mmc/protocol.h>
#include <linux/completion.h>
#include <linux/poll.h>
#include <linux/fcntl.h>
#include <linux/stat.h>
#include <linux/proc_fs.h>


#include <linux/vermagic.h>

#define MODULE_NAME			"DSPCOMM"
#define MODULE_VENDOR		"ITX security"
#define DOT					"."

#define MODULE_MAJOR		"1"
#define MODULE_MINOR		"01"
#define MODULE_BUILD		"002"

struct versioninfo_t {
	const char *rcsid;
	const char *rcsvendor;
	const char *rcsversion;
	const char *rcstime;
	const char *rcvermagic;
};

static struct versioninfo_t version = {
	"$model: " MODULE_NAME " $",
	"$vendor: " MODULE_VENDOR " $",
	"$version: " MODULE_MAJOR DOT MODULE_MINOR DOT MODULE_BUILD " $",
	"$buildtime: " __DATE__" "__TIME__ " $",
	"$magic: " VERMAGIC_STRING " $"
};

#include "nf_dspcomm.h"

#define _ALIGN_SIZE(size,align) ((size+align-1)&(u32)(~(align-1)))

/** ********************************************************************* **
 ** locals
 ** ********************************************************************* **/

static int debug = 0;
static int mmcsd_busy_gpio = SD_BUSY_GPIO;

module_param(debug, int, 0);
module_param(mmcsd_busy_gpio, int, 0);

MODULE_PARM_DESC(debug, "Debug level (0-1)");
MODULE_PARM_DESC(mmcsd_busy_gpio, "SD CTRL Busy Check GPIO");


volatile MMCSD_DAVINCI_HOST	*mmcsd_host;
volatile MMCSD_REGS_BASE	*mmcsd_regs;

static NF_DSPCOMM_DEV 		*dspcomm_dev;		// 16+16 
static NF_DSPCOMM_DSPSIDE	dspcomm_dsp[NF_DSPCOMM_MAX_DSP];

struct work_struct 			dspcomm_bh;
static NF_DSPCOMM_BH_PARAM	dspcomm_bh_param;

struct clk 					*mmcsd_clkp = NULL;
u32 				mmcsd_input_clk = 0;

#if 0
	static DEFINE_SPINLOCK(mmcsd_lock);
	
	#define LOCK_INIT     spin_lock_init(&mmcsd_lock)
	#define LOCK          spin_lock(&mmcsd_lock)
	#define UNLOCK        spin_unlock(&mmcsd_lock)
#else

#if 1
	static DECLARE_MUTEX(mmcsd_lock);
	
	#define LOCK_INIT     init_MUTEX(&mmcsd_lock)
	//#define LOCK          down_interruptible(&mmcsd_lock)
	#define LOCK          down(&mmcsd_lock)
	#define UNLOCK        up(&mmcsd_lock)
#else

	#define LOCK_INIT     
	#define LOCK          
	#define UNLOCK        
#endif

#endif

static DECLARE_COMPLETION(dspcomm_dma_completion);

#if 0

static DECLARE_MUTEX(dspcomm_dma_completion2);

#define CMPT_INIT	init_MUTEX(&dspcomm_dma_completion2)
//#define CMPT_LOCK	down_interruptible(&dspcomm_dma_completion2)
#define CMPT_LOCK	down(&dspcomm_dma_completion2)
#define CMPT_UNLOCK	up(&dspcomm_dma_completion2)

/*
# up()은 complete(),  down()은 wait_for_completion()로 대체
# 완료와 세마포어의 실질적인 차이는 대기 큐에 들어있는 스핀락을 사용하는 방법이다. 
complete()/wait_for_completion()은 이 둘을 동시에 실행하지 않는다는 것을 보장하기 
위해 스핀락을 사용하지만, up()과 down()은 대기 큐 리스트에 직렬로 접근하기 위해 
스핀락을 사용한다.
*/

#endif

static struct proc_dir_entry *dspcomm_proc_entry = NULL; 


#if 0
	
	typedef struct _PROFILE_TAG
	{
		struct  timeval	tval;
		char	tag[24];	
	} PROFILE_TAG;
	
	#define PROFILE_MAX		64
	PROFILE_TAG	profile_tag[PROFILE_MAX];
	int			profile_tcnt = 0;
	
	void profile_init( char *tag_name )
	{
		memset( profile_tag, 0x00, sizeof(profile_tag));
		do_gettimeofday( &profile_tag[0].tval  );
		memcpy( profile_tag[0].tag, tag_name, 24);	
		profile_tcnt = 0;	
	}
	
	void profile_chekpoint( char *tag_name )
	{
		if(profile_tcnt < PROFILE_MAX)
		{
			do_gettimeofday( &profile_tag[++profile_tcnt].tval  );
			memcpy( profile_tag[profile_tcnt].tag, tag_name, 24);			
		}		
	}
	
	void profile_dump()
	{
		int i = 0;
		long usec = 0;
		long sum = 0,diff;
		for(i=0; i<PROFILE_MAX; i++)
		{
			if( profile_tag[i].tval.tv_sec == 0 )
			{	
				printk("[%24s] [%10d][%06d] [%06d]\n", "sum", 0,0,(int)sum);
				break;
			}
			
			if( i == 0 )
				diff = 0;
			else
				diff = profile_tag[i].tval.tv_usec - usec;
			
			
			printk("[%24s] [%10d][%06d] [%06d]\n", profile_tag[i].tag, 
											(int)profile_tag[i].tval.tv_sec,
											(int)profile_tag[i].tval.tv_usec,
											(int)diff);
											
			usec = profile_tag[i].tval.tv_usec;	
			sum += diff;
		}		
	}
#else
	#define profile_init(aaa)
	#define profile_chekpoint(aaa)
	#define	profile_dump()
#endif


#if 0
static u32 is_mmcsd_busy = 0;
static u32 is_mmcsd_init_progress = 0;
static u32 is_mmcsd_req_queued_up = 0;
static u32 is_mmcsd_initialized = 0;
#endif

int dspcomm_major =   DSPCOMM_MAJOR; 

static int SD_write_nolock(u32 addr,  u32 *data, u32 length, int autoInc);
static int SD_read_nolock(u32 addr, u32 *data, u32 length, int autoInc);
static int SD_read_dma_nolock(u32 addr, dma_addr_t  buff_addr, u32 blk_cnt, u32 blk_size);

int SD_read(u32 addr, u32 *data, u32 length);
int SD_write(u32 addr, u32 *data, u32 length);

static int dm647_write(int dsp_id, u32 addr, u32 *data,  u32 length);
static int dm647_read(int dsp_id, u32 addr, u32 *data, u32 length);
static int dm647_read_dma(int dsp_id, u32 addr, u32 *data, u32 length, dma_addr_t buff_addr);

static void dm647_write_reg(int dsp_id, u32 addr, u32 data);
static u32 dm647_read_reg(int dsp_id, u32 addr);
static u32 dm647_write_reg_and(int dsp_id,  u32 addr, u32 data  );
static u32 dm647_write_reg_or(int dsp_id,  u32 addr, u32 data  );

static int dspcomm_send_dma_request( u32 dst_addr, u32 count );
static int dspcomm_acquire_dma_channels(MMCSD_DAVINCI_HOST *host);
static int dspcomm_release_dma_channels();
static void dspcomm_abort_dma(int data_dir);
static void dspcomm_reinit_chan(void);
static void dspcomm_dma_cb(int lch, u16 ch_status, void *data);
static irqreturn_t dspcomm_irq(int irq, void *dev_id, struct pt_regs *regs);

int dspcomm_open(struct inode *inode, struct file *filp);
int dspcomm_release(struct inode *inode, struct file *filp);
ssize_t dspcomm_read(struct file *filp, char *buf, size_t count, loff_t *f_pos);
ssize_t dspcomm_read_ddma(struct file *filp, char *buf, size_t count, loff_t *f_pos);
ssize_t dspcomm_write(struct file *filp, const char *buf, size_t count, loff_t *f_pos);
u32 dspcomm_poll(struct file *filp, poll_table *wait);
int dspcomm_ioctl(struct inode *inode, struct file *filp, u32 cmd, u32 arg);

static struct file_operations dspcomm_fops = {
    read:       dspcomm_read,
    write:      dspcomm_write,
	poll:		dspcomm_poll, 
    ioctl:      dspcomm_ioctl,
    open:       dspcomm_open,
    release:    dspcomm_release,
};

/** ********************************************************************* **
 ** locals
 ** ********************************************************************* **/


int dspcomm_open(struct inode *inode, struct file *filp)
{
	NF_DSPCOMM_DEV *dcomm_dev;
#if 0	
	int dsp = DSP(inode->i_rdev);
	int type = TYPE(inode->i_rdev);
	int chan = CHANNEL(inode->i_rdev);
#endif	
	int idx = MINOR(inode->i_rdev);	
	dcomm_dev = (NF_DSPCOMM_DEV *)filp->private_data;	
		
	if(!dcomm_dev) { 
		if(idx >= NF_DSPCOMM_MAX_DEV) return -ENODEV;
		dcomm_dev = &dspcomm_dev[idx];
		
		filp->private_data = dcomm_dev;
	}

	dcomm_dev->stat.open_cnt++;
	
	printk("dspcomm: dspid[%d] ch[%d] idx[%d]\n", 
			dcomm_dev->dsp_id, dcomm_dev->ch, idx);			
			
	return 0;
}

int dspcomm_release(struct inode *inode, struct file *filp)
{
	NF_DSPCOMM_DEV *dcomm_dev;
	dcomm_dev = (NF_DSPCOMM_DEV *)filp->private_data;	
	
	dcomm_dev->stat.close_cnt++;
    return 0;
}

/*
	u32	rx_channel_count;
	u32	rx_reserved[3];								// 12
	u32	rx_queue_len[NF_DSPCOMM_MAX_CHAN];			// 28
	u32	rx_queue_addr[NF_DSPCOMM_MAX_CHAN];			// 44
	
	u32	tx_channel_count;
	u32	tx_reserved[3];								// 48
	u32	tx_queue_len[NF_DSPCOMM_MAX_CHAN];			// 64
	u32	tx_queue_addr[NF_DSPCOMM_MAX_CHAN];			// 80                                        
		
	u32	rx_queue_head[NF_DSPCOMM_MAX_CHAN];			// 96	dm6446 write
	u32	tx_queue_tail[NF_DSPCOMM_MAX_CHAN];			// 112  dm6446 write
	u32	rx_queue_tail[NF_DSPCOMM_MAX_CHAN];			// 128	dm647 write
	u32	tx_queue_head[NF_DSPCOMM_MAX_CHAN];			// 144  dm647 write
*/	

#define RX_QTAIL(dsp_id, ch)	dspcomm_dsp[dsp_id].rx_queue_tail[ch]
#define RX_QHEAD(dsp_id, ch)	dspcomm_dsp[dsp_id].rx_queue_head[ch]
#define RX_QSIZE(dsp_id, ch)	dspcomm_dsp[dsp_id].rx_queue_len [ch]
#define RX_QADDR(dsp_id, ch)	dspcomm_dsp[dsp_id].rx_queue_addr[ch]

#define TX_QTAIL(dsp_id, ch)	dspcomm_dsp[dsp_id].tx_queue_tail[ch]
#define TX_QHEAD(dsp_id, ch)	dspcomm_dsp[dsp_id].tx_queue_head[ch]
#define TX_QSIZE(dsp_id, ch)	dspcomm_dsp[dsp_id].tx_queue_len [ch]
#define TX_QADDR(dsp_id, ch)	dspcomm_dsp[dsp_id].tx_queue_addr[ch]

#define RX_QHEAD_OFFSET(ch)		( NF_DSPCOMM_DSP_ADDR + (80 +(ch))*4 )
#define TX_QTAIL_OFFSET(ch)		( NF_DSPCOMM_DSP_ADDR + (96 +(ch))*4 )
#define RX_QTAIL_OFFSET(ch)		( NF_DSPCOMM_DSP_ADDR + (112+(ch))*4 )
#define TX_QHEAD_OFFSET(ch)		( NF_DSPCOMM_DSP_ADDR + (128+(ch))*4 )


static inline u32 _get_rx_qsize(NF_DSPCOMM_DEV *dcomm_dev)
{
	u32 size = 0;	
	u32 dsp_id = dcomm_dev->dsp_id;
	u32 ch = dcomm_dev->ch;
				
	dcomm_dev->stat.read_qsize_cnt++;
						
	RX_QTAIL(dsp_id, ch) = dm647_read_reg(dsp_id, RX_QTAIL_OFFSET(ch) );
			
	if(RX_QTAIL(dsp_id, ch) == RX_QHEAD(dsp_id, ch))
		size = 0;
	else if(RX_QTAIL(dsp_id, ch) > RX_QHEAD(dsp_id, ch))
		size = RX_QTAIL(dsp_id, ch) - RX_QHEAD(dsp_id, ch);
	else 
		size = RX_QSIZE(dsp_id, ch) - RX_QHEAD(dsp_id, ch) + RX_QTAIL(dsp_id, ch);

#ifdef DPSCOMM_DEBUG	
	printk( "rx qsize    head[%x] tail[%x] size[%d] [%d]\n", 
					RX_QHEAD(dsp_id, ch), RX_QTAIL(dsp_id, ch), size,
					RX_QTAIL(dsp_id, ch) - RX_QHEAD(dsp_id, ch)	);
#endif
			
	return size;
}

static inline u32 _get_tx_qsize(NF_DSPCOMM_DEV *dcomm_dev)
{
	u32 size;
	
	u32 dsp_id = dcomm_dev->dsp_id;
	u32 ch = dcomm_dev->ch;	
	
	dcomm_dev->stat.write_qsize_cnt++;
	
	TX_QHEAD(dsp_id, ch) = dm647_read_reg(dsp_id, TX_QHEAD_OFFSET(ch) );

	if(TX_QTAIL(dsp_id, ch) == TX_QHEAD(dsp_id, ch))
		size = 0;
	else if(TX_QTAIL(dsp_id, ch) > TX_QHEAD(dsp_id, ch))
		size = TX_QTAIL(dsp_id, ch) - TX_QHEAD(dsp_id, ch);
	else 
		size = TX_QSIZE(dsp_id, ch) - TX_QHEAD(dsp_id, ch) + TX_QTAIL(dsp_id, ch);
	
	return size;
}

static u32 _copy_from_rx_q_dma(NF_DSPCOMM_DEV *dcomm_dev, char *buf, size_t count)
{
	u32 size, csize, msize;
	u32 dsp_id = dcomm_dev->dsp_id;
	u32 ch = dcomm_dev->ch;	
				
	size = _get_rx_qsize(dcomm_dev);

	if(size==0)	//Q is empty.
		return size;

	if(count > size)
		csize = size;
	else
		csize = count;

	if(csize > NF_DSPCOMM_TMP_BUFF_SIZE)
		csize = NF_DSPCOMM_TMP_BUFF_SIZE;
		
#ifdef DPSCOMM_DEBUG			
	printk("copy_from_rx_q    size[%d] csize[%d]\n", size, csize);		
#endif	
	
	//memset(dcomm_dev->rx_tmp_buff,0x00, 32);
	
	if(RX_QHEAD(dsp_id, ch) < RX_QTAIL(dsp_id, ch))
	{
		dm647_read_dma( dsp_id, RX_QHEAD(dsp_id, ch), 
						(u32 *)dcomm_dev->rx_tmp_buff, csize, 
						dcomm_dev->rx_tmp_phys); 
		RX_QHEAD(dsp_id, ch) += csize;
				
	}else{  /* head > tail */
		
		msize = (RX_QADDR(dsp_id, ch)+RX_QSIZE(dsp_id, ch)-RX_QHEAD(dsp_id, ch));		
		if( msize > csize)
		{
			dm647_read_dma( dsp_id, RX_QHEAD(dsp_id, ch), 
							(u32 *)dcomm_dev->rx_tmp_buff, csize,  
							dcomm_dev->rx_tmp_phys);

			RX_QHEAD(dsp_id, ch) += csize;						
		}else{
			dm647_read_dma( dsp_id, RX_QHEAD(dsp_id, ch), 
							(u32 *)dcomm_dev->rx_tmp_buff, msize, 
							dcomm_dev->rx_tmp_phys);			
			
			if( (csize-msize) > 0 )
				dm647_read_dma( dsp_id, RX_QADDR(dsp_id, ch), 
							(u32 *)(dcomm_dev->rx_tmp_buff+msize), (csize-msize),
							(dcomm_dev->rx_tmp_phys+msize) );
						
			RX_QHEAD(dsp_id, ch) = RX_QADDR(dsp_id, ch) + (csize-msize);
		}		
	}

	//consistent_sync(dcomm_dev->rx_tmp_buff, NF_DSPCOMM_TMP_BUFF_SIZE, DMA_FROM_DEVICE);
	copy_to_user( buf, dcomm_dev->rx_tmp_buff, csize);		
	dm647_write_reg(dsp_id, RX_QHEAD_OFFSET(ch), RX_QHEAD(dsp_id, ch) );	
	return csize;
}


static inline u32 _get_rx_qsize_buff(NF_DSPCOMM_DEV *dcomm_dev)
{		
	u32 csize, msize;
	u32 dsp_id = dcomm_dev->dsp_id;
	u32 ch = dcomm_dev->ch;	

	//dcomm_dev->rx_tmp_len 
	//dcomm_dev->rx_tmp_pos 
	if(  dcomm_dev->rx_tmp_len == 0 )
	{				
		csize = _get_rx_qsize(dcomm_dev);
		if( csize == 0 )
			return csize;
			
		if(csize > NF_DSPCOMM_TMP_BUFF_SIZE)
			csize = NF_DSPCOMM_TMP_BUFF_SIZE;

		//printk("_get_rx_qsize_buff    csize[%d]\n", csize);		
		dcomm_dev->stat.read_qbuf_cnt++;
		
		//memset(dcomm_dev->rx_tmp_buff,0x00, 32);	
		if(RX_QHEAD(dsp_id, ch) < RX_QTAIL(dsp_id, ch))
		{
			dm647_read_dma( dsp_id, RX_QHEAD(dsp_id, ch), 
							(u32 *)dcomm_dev->rx_tmp_buff, csize, 
							dcomm_dev->rx_tmp_phys); 
			RX_QHEAD(dsp_id, ch) += csize;
					
		}else{  /* head > tail */
			
			msize = (RX_QADDR(dsp_id, ch)+RX_QSIZE(dsp_id, ch)-RX_QHEAD(dsp_id, ch));		
			if( msize > csize)
			{
				dm647_read_dma( dsp_id, RX_QHEAD(dsp_id, ch), 
								(u32 *)dcomm_dev->rx_tmp_buff, csize,  
								dcomm_dev->rx_tmp_phys);
	
				RX_QHEAD(dsp_id, ch) += csize;						
			}else{
				dm647_read_dma( dsp_id, RX_QHEAD(dsp_id, ch), 
								(u32 *)dcomm_dev->rx_tmp_buff, msize, 
								dcomm_dev->rx_tmp_phys);			
				
				if( (csize-msize) > 0 )
					dm647_read_dma( dsp_id, RX_QADDR(dsp_id, ch), 
								(u32 *)(dcomm_dev->rx_tmp_buff+msize), (csize-msize),
								(dcomm_dev->rx_tmp_phys+msize) );
							
				RX_QHEAD(dsp_id, ch) = RX_QADDR(dsp_id, ch) + (csize-msize);
			}		
		}				
#if 1
		dm647_write_reg(dsp_id, RX_QHEAD_OFFSET(ch), RX_QHEAD(dsp_id, ch) );

		if( dm647_read_reg(dsp_id, RX_QHEAD_OFFSET(ch) )
			== dm647_read_reg(dsp_id, RX_QHEAD_OFFSET(ch+1) ) )
		{
			printk("errorxxxxxxxxxxxxxxxxxxxxx\n");
			while(1);
		}
		
#else
		for(i=0;i<256;i++)
		{
			dm647_write_reg(dsp_id, RX_QHEAD_OFFSET(ch), RX_QHEAD(dsp_id, ch) );
			dm647_read_reg(dsp_id, RX_QHEAD_OFFSET(ch));
			
			dm647_write_reg(dsp_id, TX_QHEAD_OFFSET(ch), RX_QHEAD(dsp_id, ch) );
			dm647_read_reg(dsp_id, TX_QHEAD_OFFSET(ch));
			
			dm647_write_reg(dsp_id, TX_QTAIL_OFFSET(ch), RX_QHEAD(dsp_id, ch) );
			dm647_read_reg(dsp_id, TX_QTAIL_OFFSET(ch));
			
			if( dm647_read_reg(dsp_id, RX_QHEAD_OFFSET(ch) )
				== dm647_read_reg(dsp_id, RX_QHEAD_OFFSET(ch+1) ) )
			{
				printk("errorxxxxxxxxxxxxxxxxxxxxx\n");
				while(1);
			}

			if( dm647_read_reg(dsp_id, TX_QHEAD_OFFSET(ch) )
				== dm647_read_reg(dsp_id, TX_QHEAD_OFFSET(ch+1) ) )
			{
				printk("errorYYYYYYYYYYYYYYYYYYYYY\n");
				while(1);
			}			
		}	
#endif			
		dcomm_dev->rx_tmp_pos = dcomm_dev->rx_tmp_buff;
		dcomm_dev->rx_tmp_len = csize;						
	}		
	
	return dcomm_dev->rx_tmp_len;					
}


static u32 _copy_from_rx_q_dma_buff(NF_DSPCOMM_DEV *dcomm_dev, char *buf, size_t count)
{
	u32 size, csize;
				
	size = _get_rx_qsize_buff(dcomm_dev);
	if(size==0)	//Q is empty.
		return size;

	if(count > size)
		csize = size;
	else
		csize = count;		
	
	//printk("copy_from_rx_q    size[%d] csize[%d]\n", size, csize);		
	
	//consistent_sync(dcomm_dev->rx_tmp_buff, NF_DSPCOMM_TMP_BUFF_SIZE, DMA_FROM_DEVICE);
#ifdef DEBUG_NOCPY
	if(count == 32)
		copy_to_user( buf, dcomm_dev->rx_tmp_pos, csize);
#else
		copy_to_user( buf, dcomm_dev->rx_tmp_pos, csize);		
#endif		
	
	dcomm_dev->rx_tmp_pos += csize;
	dcomm_dev->rx_tmp_len -= csize;
			
	return csize;
}

static u32 _copy_from_rx_q(NF_DSPCOMM_DEV *dcomm_dev, char *buf, size_t count)
{
	u32 size, csize, msize;
	u32 dsp_id = dcomm_dev->dsp_id;
	u32 ch = dcomm_dev->ch;	
					
	size = _get_rx_qsize(dcomm_dev);

	if(size==0)	//Q is empty.
		return size;

	if(count > size)
		csize = size;
	else
		csize = count;

	if(csize > NF_DSPCOMM_TMP_BUFF_SIZE)
		csize = NF_DSPCOMM_TMP_BUFF_SIZE;

#ifdef DPSCOMM_DEBUG			
	printk("copy_from_rx_q    size[%d] csize[%d]\n", size, csize);		
#endif	

	if(RX_QHEAD(dsp_id, ch) < RX_QTAIL(dsp_id, ch))
	{
		dm647_read( dsp_id, RX_QHEAD(dsp_id, ch), 
						(u32 *)dcomm_dev->rx_tmp_buff, csize);
		RX_QHEAD(dsp_id, ch) += csize;
				
	}else{  /* head > tail */
		
		msize = (RX_QADDR(dsp_id, ch)+RX_QSIZE(dsp_id, ch)-RX_QHEAD(dsp_id, ch));		
		if( msize > csize)
		{
			dm647_read( dsp_id, RX_QHEAD(dsp_id, ch), (u32 *)dcomm_dev->rx_tmp_buff, csize);

			RX_QHEAD(dsp_id, ch) += csize;						
		}else{
			dm647_read( dsp_id, RX_QHEAD(dsp_id, ch), 
							(u32 *)dcomm_dev->rx_tmp_buff, msize);			
			
			if( (csize-msize) > 0 )
				dm647_read( dsp_id, RX_QADDR(dsp_id, ch), 
							(u32 *)(dcomm_dev->rx_tmp_buff+msize), (csize-msize) );
						
			RX_QHEAD(dsp_id, ch) = RX_QADDR(dsp_id, ch) + (csize-msize);
		}			
	}
	
	copy_to_user( buf, dcomm_dev->rx_tmp_buff, csize);			
	dm647_write_reg(dsp_id, RX_QHEAD_OFFSET(ch), RX_QHEAD(dsp_id, ch) );		
	
	return csize;
}


static u32 _copy_to_tx_q(NF_DSPCOMM_DEV *dcomm_dev, const char *buf, size_t count)	//count must be aligned by 4
{
	u32 size, rsize, csize, msize;
	u32 dsp_id = dcomm_dev->dsp_id;
	u32 ch =dcomm_dev->ch;	

	size = _get_tx_qsize(dcomm_dev);	//remain size
	if(size == TX_QSIZE(dsp_id, ch)-32 )	//Q is full. 
		return 0;
	
	rsize = (TX_QSIZE(dsp_id, ch)-32) - size;	//empty size
	if(rsize < count)
		csize = rsize;
	else
		csize = count;

	if(csize > NF_DSPCOMM_TMP_BUFF_SIZE)
		csize = NF_DSPCOMM_TMP_BUFF_SIZE;

	dcomm_dev->stat.write_qbuf_cnt++;
	copy_from_user(dcomm_dev->tx_tmp_buff, buf, csize);
	if(TX_QTAIL(dsp_id, ch) < TX_QHEAD(dsp_id, ch))
	{		
		dm647_write( dsp_id, TX_QTAIL(dsp_id, ch), (u32 *)dcomm_dev->tx_tmp_buff, csize);
		TX_QTAIL(dsp_id, ch) += csize;
						
	}else{  /* head > tail */
		
		msize = (TX_QADDR(dsp_id, ch)+TX_QSIZE(dsp_id, ch)-TX_QTAIL(dsp_id, ch));		
		if( msize > csize)
		{
			dm647_write( dsp_id, TX_QTAIL(dsp_id, ch), (u32 *)dcomm_dev->tx_tmp_buff, csize);
			TX_QTAIL(dsp_id, ch) += csize;					
		}else{			
			dm647_write( dsp_id, TX_QTAIL(dsp_id, ch), (u32 *)dcomm_dev->tx_tmp_buff, msize);
			
			if( (csize-msize) > 0 )
				dm647_write( dsp_id, TX_QADDR(dsp_id, ch), (u32 *)(dcomm_dev->tx_tmp_buff+msize) , (csize-msize) );
									
			TX_QTAIL(dsp_id, ch) = TX_QADDR(dsp_id, ch) + (csize-msize);
		}
	}
		
	dm647_write_reg(dsp_id, TX_QTAIL_OFFSET(ch), TX_QTAIL(dsp_id, ch) );				
	return csize;
}

static void dspcomm_reinit_chan(void)
{
	int sync_dev = DAVINCI_DMA_MMCRXEVT;

	sync_dev = DAVINCI_DMA_MMCRXEVT;
	davinci_stop_dma(sync_dev);
	davinci_clean_channel(sync_dev);
}

static void dspcomm_abort_dma(int data_dir)
{
	int sync_dev = DAVINCI_DMA_MMCRXEVT;
	
	davinci_stop_dma(sync_dev);
	davinci_clean_channel(sync_dev);
}


static int dspcomm_release_dma_channels()
{	
	davinci_free_dma(DAVINCI_DMA_MMCRXEVT);
	return 0;
}


static void dspcomm_dma_cb(int lch, u16 ch_status, void *data)
{	
	if (DMA_COMPLETE != ch_status) {
		printk("[DSPCOMM DMA FAILED!! 0x%04x] [%d]\n", 
					ch_status, mmcsd_host->dma_error++);

		dspcomm_abort_dma( DAVINCI_MMC_DATADIR_READ );
		//dspcomm_release_dma_channels();	
		mmcsd_host->dma_on = 0;
		mmcsd_host->dma_error = ch_status;
		complete(&dspcomm_dma_completion);
												
	}else{
		//printk("[DSPCOMM DMA OK!! 0x%04x]\n", ch_status);		
	}		

#if 0	
	dspcomm_abort_dma( DAVINCI_MMC_DATADIR_READ );
	//dspcomm_release_dma_channels();	
	complete(&dspcomm_dma_completion);	
#endif

}

static u64 dspcomm_dma_mask = 0xffffffff;
static int dspcomm_acquire_dma_channels(MMCSD_DAVINCI_HOST *host)
{
	int edma_chan_num = 0, tcc = 0, r;
	enum dma_event_q queue_no = EVENTQ_0;
		
	/* Acquire master DMA read channel */
	if ((r = davinci_request_dma(DAVINCI_DMA_MMCRXEVT, "DSPCOMM_RX",
				     dspcomm_dma_cb, host,
				     &edma_chan_num, &tcc, queue_no)) != 0) {

		printk(KERN_WARNING "dspcomm: dspcomm_acquire_dma_channels rx\n");
		return -1;
	}
//	printk("dspcomm: edma_chan_num rx[%d]\n",edma_chan_num);
	
	return 0;
 }	

static int dspcomm_send_dma_request( u32 dst_addr, u32 count)
{
	
	int sync_dev;
	u16 acnt=0, bcnt=0, ccnt=0;
	u32 src_port, dst_port;
	enum address_mode mode_src, mode_dst;
	enum fifo_width fifo_width_src, fifo_width_dst;
	u16 src_bidx, dst_bidx;
	u16 src_cidx, dst_cidx;
	u16 bcntrld;
	enum sync_dimension sync_mode;
	edmacc_paramentry_regs temp;
	
	int num_frames;

	if (count % 32 != 0) {			
		printk(KERN_WARNING "dspcomm: dspcomm_send_dma_request count[%d] \n", count);
	}
	
	acnt = 4;
	bcnt = 8;
	ccnt = num_frames = count / 32;
		
	sync_dev = DAVINCI_DMA_MMCRXEVT;
	
	src_port = MMCSD_REGS_BASE_ADDR + 0x28;
	mode_src = INCR;
	fifo_width_src = W8BIT;
	src_bidx = 0;
	src_cidx = 0;
	dst_port = dst_addr;			//sg_dma_address(sg);
	mode_dst = INCR;
	fifo_width_dst = W8BIT;	/* It's not cared as modeDsr is INCR */
	dst_bidx = acnt;
	dst_cidx = acnt * bcnt;
	bcntrld = bcnt;
	sync_mode = ABSYNC;

	if(mmcsd_host->dma_on)
	{
		printk("already dma_on!!![%d]\n", mmcsd_host->dma_on );
		while(1);
	}
	else
	{
		if(mmcsd_host->dma_error)
			printk("dma_start pre_error[%d]\n", mmcsd_host->dma_error );
			
		mmcsd_host->dma_on = 1;		
		mmcsd_host->dma_error = 0;
		//printk("dma_start !!![%d]\n", mmcsd_host->dma_on );
	}
	//dspcomm_acquire_dma_channels( mmcsd_host );
	davinci_clean_channel(DAVINCI_DMA_MMCRXEVT);
	
	davinci_set_dma_src_params(sync_dev, src_port, mode_src, fifo_width_src);
	davinci_set_dma_dest_params(sync_dev, dst_port, mode_dst, fifo_width_dst);
	davinci_set_dma_src_index(sync_dev, src_bidx, src_cidx);
	davinci_set_dma_dest_index(sync_dev, dst_bidx, dst_cidx);
	davinci_set_dma_transfer_params(sync_dev, acnt, bcnt, ccnt, bcntrld, sync_mode);
		
	//0011a004
#if 0
	davinci_get_dma_params(sync_dev, &temp);
    printk("opt: %08x\n", temp.opt);
    printk("->sam: %x\n", temp.opt & SAM);
    printk("->dam: %x\n", (temp.opt & DAM)>>1);
    printk("->syncdim: %x\n", (temp.opt & SYNCDIM)>>2);
    printk("->static: %x\n", (temp.opt & STATIC)>>3);
    printk("->edma_fwid: %x\n", (temp.opt & EDMA_FWID)>>8);
    printk("->tccmode: %x\n", (temp.opt & TCCMODE)>>11);
    printk("->tcc: %x\n", (temp.opt & TCC)>>12);
    printk("->wimode: %x\n", (temp.opt & WIMODE)>>19);
    printk("->tcinten: %x\n", (temp.opt & TCINTEN)>>20);
    printk("->itcinten: %x\n", (temp.opt & ITCINTEN)>>21);
    printk("->tcchen: %x\n", (temp.opt & TCCHEN)>>22);
    printk("->itcchen: %x\n", (temp.opt & ITCCHEN)>>23);
    printk("->secure: %x\n", (temp.opt & SECURE)>>30);
    printk("->priv: %x\n", (temp.opt & PRIV)>>31);    
    printk("src: %08x\n", temp.src);
    printk("a_b_cnt: %08x\n", temp.a_b_cnt);
    printk("dst: %08x\n", temp.dst);
    printk("src_dst_bidx: %08x\n", temp.src_dst_bidx);
    printk("link_cntrld: %08x\n", temp.link_bcntrld);
    printk("src_dst_cidx: %08x\n", temp.src_dst_cidx);
    printk("ccnt: %08x\n", temp.ccnt);
    printk("\n");

	temp.opt |= TCINTEN;			
	davinci_set_dma_params(sync_dev, &temp);
#endif
	davinci_start_dma(sync_dev);

	return 0;
}

/**
 * Convert physical address to kernel virtual address (for heap)
 * @physp: physical address
 * @return: converted kernel virtual address
 */
extern unsigned long CMEM_PhysToKernelVirt(unsigned long physp);

/**
 * Convert kernel virtual address to physical address (for heap)
 * @physp: kernel virtual address
 * @return: converted physical address
 */
extern unsigned long CMEM_KernelVirtToPhys(unsigned long kvirtp);


ssize_t dspcomm_read_ddma(struct file *filp, char *buf, size_t count, loff_t *f_pos)
{
	int ssize = 0; 
    NF_DSPCOMM_DEV *dcomm_dev = filp->private_data; 
	u32 size, csize, msize;
	u32 dsp_id = dcomm_dev->dsp_id;
	u32 ch = dcomm_dev->ch;
	
	unsigned long phys_addr = (unsigned long)buf;
	unsigned long virt_addr = CMEM_PhysToKernelVirt( phys_addr );

#if 0
	printk("%s phys[%p] kernel_virt[%p] size[%d]\n", 
				__FUNCTION__, phys_addr, virt_addr , count);
#endif

#ifdef DELAY_READ
	if( ch == 0 
		&& jiffies_64 < dcomm_dev->last_jiffies_64 
		&& dcomm_dev->last_rxq_len < NF_DSPCOMM_TMP_BUFF_SIZE )
	{
			dcomm_dev->stat.read_wait_cnt++;
			interruptible_sleep_on(&dcomm_dev->wait_rxq);
			if (signal_pending(current))	//a signal arrived
				return -ERESTARTSYS;	//tell to fs layer to handle it
	}	
#endif  
				
	size = _get_rx_qsize(dcomm_dev);

	if(size==0)	//Q is empty.
		return size;

	if(count > size)
		csize = size;
	else
		csize = count;

	if(csize > NF_DSPCOMM_TMP_BUFF_SIZE)
		csize = NF_DSPCOMM_TMP_BUFF_SIZE;
							
	//memset(dcomm_dev->rx_tmp_buff,0x00, 32);	
	if(RX_QHEAD(dsp_id, ch) < RX_QTAIL(dsp_id, ch))
	{
		dm647_read_dma( dsp_id, RX_QHEAD(dsp_id, ch), 
						(u32 *)virt_addr, csize, 
						phys_addr); 

		RX_QHEAD(dsp_id, ch) += csize;
				
	}else{  /* head > tail */
		
		msize = (RX_QADDR(dsp_id, ch)+RX_QSIZE(dsp_id, ch)-RX_QHEAD(dsp_id, ch));		
		if( msize > csize)
		{
			dm647_read_dma( dsp_id, RX_QHEAD(dsp_id, ch), 
							(u32 *)virt_addr, csize,  phys_addr);

			RX_QHEAD(dsp_id, ch) += csize;						
		}else{
			dm647_read_dma( dsp_id, RX_QHEAD(dsp_id, ch), 
							(u32 *)virt_addr, msize, phys_addr);			
			
			if( (csize-msize) > 0 )
				dm647_read_dma( dsp_id, RX_QADDR(dsp_id, ch), 
							(u32 *)(virt_addr+msize), (csize-msize),
							(phys_addr+msize) );
						
			RX_QHEAD(dsp_id, ch) = RX_QADDR(dsp_id, ch) + (csize-msize);
		}		
	}

	dm647_write_reg(dsp_id, RX_QHEAD_OFFSET(ch), RX_QHEAD(dsp_id, ch) );	

#ifdef DELAY_READ
	dcomm_dev->last_jiffies_64 = jiffies_64 + HZ/8;
	dcomm_dev->last_rxq_len = size; 
#endif
				
	return csize;
}

volatile int read_call_cnt = 0;
ssize_t dspcomm_read(struct file *filp, char *buf, size_t count, loff_t *f_pos)
{
	int ssize = 0; 
    NF_DSPCOMM_DEV *dcomm_dev = filp->private_data; 
    
	count = _ALIGN_SIZE(count,4);	//needed?	

	dcomm_dev->stat.read_cnt++;
	
#ifdef DPSCOMM_DEBUG	
	printk("read call %d count[%d]\n", ++read_call_cnt, count);
#endif		
	if(count==0)
		return count;

	if(dcomm_dev->rxq_len ==0)
		return 0;		

	/* if direct_dma enable */
	if(dcomm_dev->direct_dma)
		return dspcomm_read_ddma(filp, buf, count, f_pos);

#ifdef SD_DMA_ENABLE
	ssize = _copy_from_rx_q_dma_buff(dcomm_dev, buf, count);		
#else
	ssize = _copy_from_rx_q(dcomm_dev, buf, count);
#endif	
	if(ssize == 0)
	{
		if(!(filp->f_flags & O_NONBLOCK))
		{
			do{
				dcomm_dev->stat.read_wait_cnt++;
				interruptible_sleep_on(&dcomm_dev->wait_rxq);
				if (signal_pending(current))	//a signal arrived
					return -ERESTARTSYS;	//tell to fs layer to handle it
					
#ifdef SD_DMA_ENABLE
				ssize = _copy_from_rx_q_dma_buff(dcomm_dev, buf, count);
#else
				ssize = _copy_from_rx_q(dcomm_dev, buf, count);
#endif
				if(ssize < 0)
					return ssize;	//error
					
			}while(ssize == 0);
		}
		else
		{
			return -EAGAIN;
		}
	}

	dcomm_dev->stat.read_kbyte +=  (ssize>>10);
	
#ifdef DPSCOMM_DEBUG		
	printk("read call %d rtn[%d]\n", read_call_cnt, ssize);
#endif	
	return ssize;
}

volatile int write_call_cnt = 0;
ssize_t dspcomm_write(struct file *filp, const char *buf, size_t count, loff_t *f_pos)
{
	int ssize =0 ;
    NF_DSPCOMM_DEV *dcomm_dev = filp->private_data; 
	
	count = _ALIGN_SIZE(count,4);	//needed?
	
	dcomm_dev->stat.write_cnt++;
	
#ifdef DPSCOMM_DEBUG			
	printk("write call %d\n", write_call_cnt++);
#endif

	if(count==0)
		return count;
	
	if(dcomm_dev->txq_len == 0)
		return 0;		
		
	ssize = _copy_to_tx_q(dcomm_dev, buf, count);
	if(ssize == 0)
	{
		if(!(filp->f_flags & O_NONBLOCK))
		{
			do{
				
				dcomm_dev->stat.write_wait_cnt++;
				interruptible_sleep_on(&dcomm_dev->wait_txq);

				if (signal_pending(current))	//a signal arrived
					return -ERESTARTSYS;	//tell to fs layer to handle it
					
				ssize = _copy_to_tx_q(dcomm_dev, buf, count);
				if(ssize < 0)
					return ssize;	//error
					
			}while(ssize == 0);
		}
		else
		{
			return -EAGAIN;
		}
	}
	
	dcomm_dev->stat.write_kbyte +=  (ssize>>10);
	return ssize;
}

u32 dspcomm_poll(struct file *filp, poll_table *wait)
{
	u32 mask = 0;
	int size = 0;
	
    NF_DSPCOMM_DEV *dcomm_dev = filp->private_data; 	
	
	poll_wait(filp, &dcomm_dev->wait_rxq, wait);	
	
	if( (size = _get_rx_qsize_buff(dcomm_dev)) > 0 )
	{
		mask |= POLLIN | POLLRDNORM;
	}

#if 0
	printk("poll dspid[%d][%d] size[%d]\n", 
				dcomm_dev->dsp_id, dcomm_dev->ch, size);
#endif	

	return mask;
}


int dspcomm_ioctl(struct inode *inode, struct file *filp, 
					u32 cmd, u32 arg)
{
	int r;
	int err, size,val;
	NF_DSPCOMM_DEV *dcomm_dev = filp->private_data; 
	
	NF_DSPCOMM_IOCTL_COMM	ioctl_comm;
	
	u64	tick = 0;
	
	if (_IOC_TYPE(cmd) != DSPCOMM_IOCTL_MAGIC)	return -EINVAL;
	if (_IOC_NR(cmd) >= DSPCOMM_IOCTL_NR)		return -EINVAL;
	
	size = _IOC_SIZE(cmd);
	
	if (size) {
		err = 0;
		if (_IOC_DIR(cmd) & _IOC_READ)
			err = verify_area(VERIFY_WRITE, (void *)arg, size);
		else if (_IOC_DIR(cmd) & _IOC_WRITE)
			err = verify_area(VERIFY_READ, (void *)arg, size);
		
		if (err)
			return err;
	} 			
			 	 	 	 	 	 		 	 	 	 	 	 	
	switch(cmd)
	{
		case DSPCOMM_IOCTL_GET_RXQSIZE:
			size = _get_rx_qsize(dcomm_dev);
			r = copy_to_user((char *)arg, &size, sizeof(size));
			break;
		case DSPCOMM_IOCTL_GET_TXQSIZE:
			size = _get_tx_qsize(dcomm_dev);
			r = copy_to_user((char *)arg, &size, sizeof(size));
			break;
			
		case DSPCOMM_IOCTL_SET_DDMA:			
			r = copy_from_user((void *)&val,(void *)arg, size); 
			dcomm_dev->direct_dma = val;
			break;

		case DSPCOMM_IOCTL_GET_TICK0:
			dm647_read( 0, NF_DSPCOMM_TICK_ADDR, &tick, sizeof(u64));
			r = copy_to_user((char *)arg, &tick, sizeof(tick));
			break;
			
		case DSPCOMM_IOCTL_GET_TICK1:
			dm647_read( 1, NF_DSPCOMM_TICK_ADDR, &tick, sizeof(u64));
			r = copy_to_user((char *)arg, &tick, sizeof(tick));
			break;

		case DSPCOMM_IOCTL_DEBUG_READ:
			r = copy_from_user((void *)&ioctl_comm,(void *)arg, 12 );  // dsp_id, addr, len
			if(r)
				return r;
				
			if(	ioctl_comm.dsp_id >NF_DSPCOMM_MAX_DSP )
				return -EFAULT;

			if(	ioctl_comm.len > sizeof(ioctl_comm.buff) || ioctl_comm.len == 0)
				return -EFAULT;
				
			dm647_read( ioctl_comm.dsp_id, ioctl_comm.addr, ioctl_comm.buff, ioctl_comm.len);						
			r = copy_to_user((void *)arg, (void *)&ioctl_comm, 12 + ioctl_comm.len ); 
			break;
			
		case DSPCOMM_IOCTL_DEBUG_WRITE:	

			r = copy_from_user((void *)&ioctl_comm,(void *)arg, size );  
			if(r)
				return r;
				
			if(	ioctl_comm.dsp_id >NF_DSPCOMM_MAX_DSP )
				return -EFAULT;

			if(	ioctl_comm.len > sizeof(ioctl_comm.buff) || ioctl_comm.len == 0)
				return -EFAULT;
				
			dm647_write( ioctl_comm.dsp_id, ioctl_comm.addr, ioctl_comm.buff, ioctl_comm.len);			
			r = 0;			
			break;
			
		default:
			return -EFAULT;
			break;			
	}
	
	if(r)
		return -EFAULT;
					
	return 0;
}

static u32 dm647_write_reg_or(int dsp_id,  u32 addr, u32 data )
{
	u32 tmp_val;	
	
	tmp_val = dm647_read_reg( dsp_id, addr );
	tmp_val |= data;
	
	dm647_write_reg( dsp_id, addr, tmp_val);
	
	return tmp_val;
	
}
static u32 dm647_write_reg_and(int dsp_id,  u32 addr, u32 data  )
{
	u32 tmp_val;	
	
	tmp_val = dm647_read_reg( dsp_id, addr );
	tmp_val &= data;
	
	dm647_write_reg( dsp_id, addr, tmp_val);
	
	return tmp_val;	
}

static void dm647_write_reg(int dsp_id, u32 addr, u32 data)
{
	dm647_write( dsp_id, addr, &data, 4);
}

static u32 dm647_read_reg(int dsp_id, u32 addr)
{
	u32	data = 0;
				
	dm647_read( dsp_id, addr, &data, 4);	
	return data;
}

static int dm647_write(int dsp_id, u32 addr, u32 *data,  u32 length)
{
	//u32 init_table_write[] = {0x02010201, 0xe0000000>>2}; //sdram
	u32 init_table_write[] = {0x02010201, 0x00a00000>>2};	// iram
	
	u32 block_cnt = 0; 
	u32 extra_byte = 0;
	
	u32 reg_ctrl;
	u32 reg_addr;
	u32 reg_data;
				
	init_table_write[1] = addr>>2;

	block_cnt = length/SD_BLOCK_SIZE;
	extra_byte = length%SD_BLOCK_SIZE;	
		
	if( dsp_id == 0)
	{
		reg_ctrl = AHPIW_CON;
		reg_addr = AHPIW_ADDR;
		reg_data = AHPIW_ADATA;			
	}		
	else
	{
		reg_ctrl = BHPIW_CON;
		reg_addr = BHPIW_ADDR;
		reg_data = BHPIW_ADATA;		
	}		

#if 1	
	if(  length == 4 )
	{
		if( dsp_id == 0)
			reg_data = AHPIW_FDATA;			
		else
			reg_data = BHPIW_FDATA;		
	}
#endif
	
	LOCK;
					
//	printf("xHPIW_CON [%x] [%x] [%d]\n", addr, data, length);
	SD_write_nolock(reg_ctrl, init_table_write, 4, 0); // command

//	printf("xHPIW_ADDR\n");
	SD_write_nolock(reg_addr, init_table_write+1, 4, 0); // command
	if( addr == RX_QHEAD_OFFSET(1) )
	{
		printk("xHPIW_CON [%x] [%x] [%d]\n", addr, data, length);				
		while(1);				
	}
		
//	printf("xHPIW_ADATA\n");
	while( block_cnt>0 ) {
		SD_write_nolock(reg_data, data, SD_BLOCK_SIZE, 0);
		
		--block_cnt;
		data += SD_BLOCK_SIZE/4;
		
#if 0		
		if( !(block_cnt % 256) ) 
			printf("xHPIW_ADATA [%x] [%x] [%d]\n", addr, data, block_cnt);
#endif
	
	}
	
	if( extra_byte > 0 )
		SD_write_nolock(reg_data, data, extra_byte, 0);

	UNLOCK;
	
	return 	length;
}

static int dm647_read(int dsp_id, u32 addr, u32 *data, u32 length)
{
	//u32 init_table_read[]  = {0x0A010A01, 0xe0000000>>2, 64};
	u32 init_table_read[] = {0x0A010A01, 0x00a00000>>2, 64};	// iram

	u32 block_cnt = 0; 
	u32 extra_byte = 0;

	u32 reg_ctrl;
	u32 reg_addr;
	u32 reg_data;
			
	init_table_read[1] = addr>>2;
	
	block_cnt = length/SD_BLOCK_SIZE;
	extra_byte = length%SD_BLOCK_SIZE;		

	if( dsp_id == 0)
	{
		reg_ctrl = AHPIR_CON;
		reg_addr = AHPIR_ADDR;
		reg_data = AHPIR_ADATA;					
	}
	else
	{
		reg_ctrl = BHPIR_CON;
		reg_addr = BHPIR_ADDR;
		reg_data = BHPIR_ADATA;		
	}
	
	LOCK;
			
	//printk("xHPIW_CON [%x] [%x] [%d]\n", addr, data, length);
	SD_write_nolock(reg_ctrl, init_table_read, 4, 0); // command

	//printk("xHPIW_ADDR\n");
	SD_write_nolock(reg_addr, init_table_read+1, 4, 0); // command

	//printk("xHPIR_ADATA\n");
	while( block_cnt>0 ) {
		SD_read_nolock(reg_data, data, SD_BLOCK_SIZE, 0);
		
		--block_cnt;
		data += SD_BLOCK_SIZE/4;		
	}

	if( extra_byte > 0 )
		SD_read_nolock(reg_data, data, extra_byte, 0);

	UNLOCK;	
	
	return 	length;	
}

static int dm647_read_dma(int dsp_id, u32 addr, u32 *data, u32 length, dma_addr_t buff_addr)
{
	//u32 init_table_read[]  = {0x0A010A01, 0xe0000000>>2, 64};
	u32 init_table_read[] = {0x0A010A01, 0x00a00000>>2, 64};	// iram

	u32 lblock_cnt = 0, sblock_cnt = 0;
	u32 extra_byte = 0;

	u32 reg_ctrl;
	u32 reg_addr;
	u32 reg_data;
			
	profile_init("dm647_read_dma");
			
	init_table_read[1] = addr>>2;
	
	lblock_cnt = length/SD_BLOCK_SIZE;
	//sblock_cnt = (length%SD_BLOCK_SIZE)/SD_FIFO_SIZE;		
	//extra_byte = length%SD_FIFO_SIZE;	
	extra_byte = length%SD_BLOCK_SIZE;	
							
	if( dsp_id == 0)
	{
		reg_ctrl = AHPIR_CON;
		reg_addr = AHPIR_ADDR;
		reg_data = AHPIR_ADATA;					
	}
	else
	{
		reg_ctrl = BHPIR_CON;
		reg_addr = BHPIR_ADDR;
		reg_data = BHPIR_ADATA;		
	}

	//printk("xHPIR_ADATA [%d][%d][%d][%d]\n", length, lblock_cnt, sblock_cnt, extra_byte);
	
	profile_chekpoint("bf lock");
	LOCK;
	profile_chekpoint("af lock");
	
#ifdef 	DPSCOMM_DEBUG_RD_DMA
	printk("xHPIW_CON [%x] [%x] [%d]\n", addr, data, length);
#endif	
	SD_write_nolock(reg_ctrl, init_table_read, 4, 0); // command
	profile_chekpoint("ctrl reg");
	
#ifdef 	DPSCOMM_DEBUG_RD_DMA
	printk("xHPIW_ADDR\n");
#endif	
	SD_write_nolock(reg_addr, init_table_read+1, 4, 0); // command
	profile_chekpoint("addr reg");
	
	if( lblock_cnt > 0 )
	{
		SD_read_dma_nolock(reg_data, buff_addr, lblock_cnt, SD_BLOCK_SIZE);
		
		buff_addr += lblock_cnt*SD_BLOCK_SIZE;
		data += lblock_cnt*SD_BLOCK_SIZE/4;
	}
	profile_chekpoint("large blk");
	if( sblock_cnt > 0 )
	{
		SD_read_dma_nolock(reg_data, buff_addr, sblock_cnt, SD_FIFO_SIZE);
		
		buff_addr += sblock_cnt*SD_FIFO_SIZE;
		data += sblock_cnt*SD_FIFO_SIZE/4;
	}
	profile_chekpoint("small blk");
	
	if( extra_byte > 0 )
		SD_read_nolock(reg_data, data, extra_byte, 0);

	profile_chekpoint("ext blk");
			
	UNLOCK;
	
	profile_dump();
	//printk("len[%d]\n", length );
	return length;			
}

static int SD_BUSY( char *str)
{
	int cnt = TIMEOUT_CNT;	
	while( __gpio_get(mmcsd_busy_gpio) && --cnt )
	{
		if(cnt == 0 ) 
		{
			printk("%s timeout 0\n", str);	
			cnt = TIMEOUT_CNT;
		}
	}
		
	return 0;	
}
static int SD_write_nolock(u32 addr, u32 *data, u32 length, int autoInc)
{
	u32 i;
	u32 block_num = 1;		
	u32 fifoItrCount, extraBytes; 
	int cnt;

	//profile_init("SD_write_nolock");

	fifoItrCount=length/SD_FIFO_SIZE;
	extraBytes=length%SD_FIFO_SIZE;
	
	SD_BUSY("wr");

	mmcsd_regs->mmc_ctl = 0x00000007;	// sd reset
	mmcsd_regs->mmc_ctl = 0x00000004;	

	mmcsd_regs->mmc_fifo_ctl |= 0x01;		// reset
	mmcsd_regs->mmc_fifo_ctl = 0x00;
	mmcsd_regs->mmc_fifo_ctl |= (1 << 1);	// FIFODIR : write
	mmcsd_regs->mmc_fifo_ctl |= (1 << 2);	// FIFOLEV : 256bits

	mmcsd_regs->mmc_blen = length;//BLOCK_LENGTH;
	mmcsd_regs->mmc_nblk = block_num;
	mmcsd_regs->mmc_arghl = autoInc << 31 | addr<<19 | ((block_num & 0x7f)<<12) | ( (length/2) & 0xfff);

	mmcsd_regs->mmc_im = 0;
	
	//profile_chekpoint("set reg PWR");
						
	mmcsd_regs->mmc_cmd = 0x2000 | 0x0800 | MMCSD_WRITE_SINGLE_BLOCK;		
	
	//profile_chekpoint("issue cmd PWR");

retry0:
		
	cnt = TIMEOUT_CNT;
	while( !(mmcsd_regs->mmc_arghl == mmcsd_regs->mmc_rsp67) && --cnt );
	
	//profile_chekpoint("ack cmd PWR");
	
	if( cnt == 0 )
	{
			printk("wr timeout 0\n");	
			goto retry0;			
	}
	
	while(fifoItrCount>0 )
	{

retry1:
		//SD_INT_wait();
		cnt = TIMEOUT_CNT;
		while( !(mmcsd_regs->mmc_st1 & 0x20) && --cnt );
		
		if( cnt == 0 )
		{
			printk("wr timeout 1\n");			
			goto retry1;			
		}
						
		mmcsd_regs->mmc_dxr = *data++;
		mmcsd_regs->mmc_dxr = *data++;
		mmcsd_regs->mmc_dxr = *data++;
		mmcsd_regs->mmc_dxr = *data++;

		mmcsd_regs->mmc_dxr = *data++;
		mmcsd_regs->mmc_dxr = *data++;
		mmcsd_regs->mmc_dxr = *data++;
		mmcsd_regs->mmc_dxr = *data++;
		
		--fifoItrCount;
	}
	
	//profile_chekpoint("fifoIter out PWR");
	
	if( extraBytes>0  )
	{
		
retry2:
		//SD_INT_wait();		
		cnt = TIMEOUT_CNT;
		while( !(mmcsd_regs->mmc_st1 & 0x20) && --cnt );

		if( cnt == 0 )
		{
			printk("wr timeout 2\n");			
			goto retry2;
		}		
		
		for(i=0 ; i< extraBytes/4 ; i++){
			mmcsd_regs->mmc_dxr = *data++;
		}
	}		

	//profile_chekpoint("ext out PWR");
	
	//mmcsd_regs->MMCIM &= ~0x04;			
	//udelay(50);
	
	//profile_chekpoint("delay PWR");
	
	//profile_dump();
		
	return length;	
}

static int SD_read_dma_nolock(u32 addr, dma_addr_t  buff_addr, 
					u32 blk_cnt, u32 blk_size)
{
	u32 length = blk_cnt*blk_size;
	u32 autoInc = 0;	
	int ret;
	
	//profile_init("SD_read_dma_nolock");
	SD_BUSY("dma");
		
	mmcsd_regs->mmc_ctl = 0x00000007;	// sd reset
	mmcsd_regs->mmc_ctl = 0x00000004;	
	
	mmcsd_regs->mmc_fifo_ctl |= 0x01;		// reset
	mmcsd_regs->mmc_fifo_ctl = 0x00;
	mmcsd_regs->mmc_fifo_ctl |= (1 << 2);	// FIFOLEV : 256bits
	
	mmcsd_regs->mmc_blen = blk_size;
	mmcsd_regs->mmc_nblk = blk_cnt;
	mmcsd_regs->mmc_arghl = autoInc << 31 | addr<<19 | ((blk_cnt & 0x7f)<<12) | ((blk_size/2) & 0xfff);

	mmcsd_regs->mmc_im = (MMCSD_EVENT_BLOCK_XFERRED | MMCSD_EVENT_ERROR_DATACRC );

	profile_chekpoint("set reg");
//#define DPSCOMM_DEBUG_RD_DMA 
	

#ifdef DPSCOMM_DEBUG_RD_DMA	
	printk("bef -----------------------------0000 [%d][%d]\n", blk_cnt, blk_size);
#endif	
	
	dspcomm_send_dma_request( buff_addr, length );
	profile_chekpoint("req dma");
	
#ifdef DPSCOMM_DEBUG_RD_DMA	
	printk("bef -----------------------------aaaa\n");
#endif
					
	if(	blk_cnt > 1) 
		mmcsd_regs->mmc_cmd = 0x2000 | MMCSD_READ_MULTI_BLOCK;	
	else
		mmcsd_regs->mmc_cmd = 0x2000 | MMCSD_READ_SINGLE_BLOCK;	

	profile_chekpoint("issue cmd");	
#ifdef DPSCOMM_DEBUG_RD_DMA	
	printk("aft -----------------------------bbbb\n");
#endif

	//profile_chekpoint("wait complete11");			
#if 1
	wait_for_completion(&dspcomm_dma_completion);
	if(mmcsd_host->dma_error != 0)
	{
		printk("%s DMA ERR addr[%x] buff_addr[%x] blk_cnt[%d] blk_size[%d]\n",
					__FUNCTION__, addr, buff_addr, blk_cnt, blk_size);					
	}

#else
	ret = wait_for_completion_interruptible(&dspcomm_dma_completion);
	if(ret != 0)
		printk("%s wait_for_completion_interruptible ret[%d]\n", __FUNCTION__, ret);
#endif		
	profile_chekpoint("wait complete22");
	
#ifdef DPSCOMM_DEBUG_RD_DMA
	printk("aft -----------------------------cccc\n");	
#endif	

	//profile_dump();
	//printk("len[%d]\n", length );
	return length;			
}

static int SD_read_nolock(u32 addr, u32 *data, u32 length, int autoInc)
{
	u32 i;
	
	u32 block_num = 1;
	u32 fifoItrCount, extraBytes, block_len = 0; 
	int cnt;
		
	//profile_init("SD_read_nolock");	
	
	fifoItrCount=length/SD_FIFO_SIZE; // 2
	extraBytes=length%SD_FIFO_SIZE;		// 28
	block_len = (fifoItrCount + ( (extraBytes>0)? 1 : 0) )*SD_FIFO_SIZE; // 3*32
	
	//printk("[%d][%d][%d][%d]\n", length, fifoItrCount, extraBytes, block_len);
	
	SD_BUSY("rd");

	mmcsd_regs->mmc_ctl = 0x00000007;	// sd reset
	mmcsd_regs->mmc_ctl = 0x00000004;	

	i = mmcsd_regs->mmc_st0;
	
	mmcsd_regs->mmc_fifo_ctl |= 0x01;		// reset
	mmcsd_regs->mmc_fifo_ctl = 0x00;
	mmcsd_regs->mmc_fifo_ctl |= (1 << 2);	// FIFOLEV : 256bits	
	
	mmcsd_regs->mmc_blen = block_len;
	mmcsd_regs->mmc_nblk = block_num;
	mmcsd_regs->mmc_arghl = autoInc << 31 | addr<<19 | ((block_num & 0x7f)<<12)|((block_len/2) & 0xfff);

	mmcsd_regs->mmc_im = 0;
		
	//profile_chekpoint("set reg PIO");
	
	mmcsd_regs->mmc_cmd = 0x2000 | MMCSD_READ_SINGLE_BLOCK ;
	//profile_chekpoint("issue cmd PIO");		

	while(fifoItrCount>0 )
	{
retry1:
		//SD_INT_wait();
		cnt = TIMEOUT_CNT;
		while( !(mmcsd_regs->mmc_st1 & 0x40) && --cnt );		
		if( cnt == 0 )
		{
			printk("rd timeout 1 len[%d] fifoIter[%d]/[%d]\n", 
						length, fifoItrCount, length/SD_FIFO_SIZE);	
			goto retry1;
		}
								
		*data++ = mmcsd_regs->mmc_drr;		
		*data++ = mmcsd_regs->mmc_drr;		
		*data++ = mmcsd_regs->mmc_drr;		
		*data++ = mmcsd_regs->mmc_drr;		

		*data++ = mmcsd_regs->mmc_drr;		
		*data++ = mmcsd_regs->mmc_drr;		
		*data++ = mmcsd_regs->mmc_drr;		
		*data++ = mmcsd_regs->mmc_drr;		
		
		--fifoItrCount;		
	}
	
	//profile_chekpoint("fifoIter out PIO");		
	
	if( extraBytes>0  )
	{		

retry2:		
		cnt = TIMEOUT_CNT;
		while( !(mmcsd_regs->mmc_st1 & 0x40) && --cnt );
			
		if(cnt == 0)
		{
			printk("rd timeout 2 len[%d] extra[%d]\n", length, extraBytes);
			goto retry2;
		}
		
		for(i=0 ; i<(extraBytes/4) ; i++){
#if 0
			// FIFOEMP check 0:not empty
			cnt = TIMEOUT_CNT;
			while( (mmcsd_regs->mmc_st1 & 0x20) && --cnt );
			
			if(cnt == 0)
			{
				printk("rd timeout 2 extra[%d][%d]\n", extraBytes, i);
				while(1);
			}
#endif			
			*data++ = mmcsd_regs->mmc_drr;
		}
		
		for(i=0 ; i<((block_len-length)/4) ; i++)
		{
			cnt = mmcsd_regs->mmc_drr; // garbeage
		}
	}
		
	//profile_chekpoint("ext out PIO");		
	
	//profile_dump();
#if 0		
	for(i=0 ; i<(length/4) ; i++){				
		// FIFOEMP check 0:not empty 				
		while( (mmcsd_regs->mmc_st1 & 0x20) );		
		
		*data++ = mmcsd_regs->mmc_drr;				
	}
#endif
			
	//udelay(30);	
	return length;
}

int SD_read(u32 addr, u32 *data, u32 length)
{
	int ret = 0;
	LOCK;
	
	ret = SD_read_nolock( addr, data, length, 1);
		
	UNLOCK;	
	return ret;
}

int SD_write(u32 addr, u32 *data, u32 length)
{
	int ret = 0;
	LOCK;

	ret = SD_write_nolock( addr, data, length, 1);
		
	UNLOCK;	
	return ret;
}

EXPORT_SYMBOL(SD_read);
EXPORT_SYMBOL(SD_write);

static u32  q_size(u32 qsize, u32 head, u32 tail)
{
	u32 size = 0;
	
	if( tail == head)
		size = 0;
	else if(tail>head)
		size = tail-head;
	else 
		size = qsize - head + tail;
		
	return size;
}

static int proc_fxn(char *page, char **start, off_t offset, int len,
                    int *eof, void *data)
{

    int i,j;
	char *p = page;
	char buff[2048];
	char ver[128];
		
	DspMonObj_t *ptmp =(DspMonObj_t *)buff;
	NF_DSPCOMM_DSPSIDE *pdcomm =(NF_DSPCOMM_DSPSIDE *)buff;

	p += sprintf(p, "hello dspcomm[%d]\n\n",len);

	for(i=0; i<NF_DSPCOMM_MAX_DSP; i++ )
	{		
		// dsp run 상태 정보 보기
		memset( buff, 0x00, sizeof(buff));

		// dsp run 상태 정보 보기
		memset( ver, 0x00, sizeof(ver));
		dm647_read( i, NF_DSPCOMM_VERSION_ADDR, (u32 *)ver, sizeof(ver) );

				
		dm647_read( i, NF_DSPCOMM_MON_ADDR, (u32 *)ptmp, 
							_ALIGN_SIZE(sizeof(DspMonObj_t),32) );
		

		p += sprintf(p, "dsp_id[%d] progress[%x] disp_cnt[%d] ver[%s]\n",
					i , ptmp->progress, ptmp->display_cnt, ver);
				
		p += sprintf(p, "dis_underrun[%d] dis_swap_err[%d] dis_recfg_err[%d]\n",
						ptmp->dis_underrun, ptmp->dis_swap_err, ptmp->dis_recfg_err );

							
		for(j=0; j<8; j++ )
		{		
			p += sprintf(p, "ch[%d] %d %d %d  %d %d  %d %d %d  %d %d %d  %d %d %d %d\n", j, 
							ptmp->sys_cnt[j].cap_cnt, ptmp->sys_cnt[j].cap_skip, 
							ptmp->sys_cnt[j].cap_exceed,
							ptmp->sys_cnt[j].live_post_fail, ptmp->sys_cnt[j].live_queued,
							ptmp->sys_cnt[j].enc_cnt, ptmp->sys_cnt[j].enc_post_fail, 
							ptmp->sys_cnt[j].enc_queued, 							
							ptmp->sys_cnt[j].md_cnt, ptmp->sys_cnt[j].md_post_fail, ptmp->sys_cnt[j].md_queued, 
							ptmp->sys_cnt[j].cap_overrun, ptmp->sys_cnt[j].cap_short_fd,
							ptmp->sys_cnt[j].cap_swap_err, ptmp->sys_cnt[j].cap_recfg_err );
							
		}
		p += sprintf(p, "\n");
						
	}
	p += sprintf(p, "cap[cnt skip exceed]  live[fail que] enc[cnt fail que] md[cnt fail que] cap[ovrun sfd swerr recfg]\n\n");
	
	for(i=0; i<NF_DSPCOMM_MAX_DSP; i++ )
	{		
		// dsp run 상태 정보 보기
		memset( buff, 0x00, sizeof(buff));
				
		dm647_read( i, NF_DSPCOMM_DSP_ADDR, (u32 *)pdcomm, 
						_ALIGN_SIZE(sizeof(NF_DSPCOMM_DSPSIDE),32) );
		
		p += sprintf(p, "ver[%x] dsp_id[%d] rx_cnt[%d] tx_cnt[%d]\n",
							pdcomm->version, pdcomm->dsp_id, 
							pdcomm->rx_channel_count,
							pdcomm->tx_channel_count  );
#if 1					
		for(j=0; j<16; j++ )
		{		
			int size;
																				
			if(pdcomm->rx_queue_len[j] > 0 || pdcomm->tx_queue_len[j] > 0)			
			{
				size = q_size( pdcomm->rx_queue_len[j],
									pdcomm->rx_queue_head[j],
									pdcomm->rx_queue_tail[j] );
									
				p += sprintf(p,"[%2d] rx a[%8x](%6x) h[%8x] t[%8x] [%d]\n", j,
								pdcomm->rx_queue_addr[j], 
								pdcomm->rx_queue_len[j], 
								pdcomm->rx_queue_head[j], 
								pdcomm->rx_queue_tail[j], size);	

				size = q_size( pdcomm->tx_queue_len[j],
									pdcomm->tx_queue_head[j],
									pdcomm->tx_queue_tail[j] );

				p += sprintf(p,"     tx a[%8x](%6x) h[%8x] t[%8x] [%d]\n", 
								pdcomm->tx_queue_addr[j], 
								pdcomm->tx_queue_len[j], 
								pdcomm->tx_queue_head[j], 
								pdcomm->tx_queue_tail[j], size);
			}
		}
		p += sprintf(p, "\n");
#endif						
	}    

	p +=  sprintf(p,"dspcomm stat\n");
    for (i=0; i < NF_DSPCOMM_MAX_DEV; i++) {    	

		if(dspcomm_dev[i].stat.open_cnt > 0)
		{						
			p += sprintf(p,"[%d][%02d] o/c[%d][%d] read[%d]q[%d]k[%d] write[%d]q[%d]k[%d]\n",
							dspcomm_dev[i].dsp_id,
							dspcomm_dev[i].ch,
							dspcomm_dev[i].stat.open_cnt,
							dspcomm_dev[i].stat.close_cnt,							
							dspcomm_dev[i].stat.read_cnt,
							dspcomm_dev[i].stat.read_qbuf_cnt,
							dspcomm_dev[i].stat.read_kbyte,
							dspcomm_dev[i].stat.write_cnt,
							dspcomm_dev[i].stat.write_qbuf_cnt,
							dspcomm_dev[i].stat.write_kbyte);
		}
	}		
	
	*eof = 1;
    return (p - page);
} 

static irqreturn_t dspcomm_irq(int irq, void *dev_id, struct pt_regs *regs)
{
	MMCSD_DAVINCI_HOST *host = (MMCSD_DAVINCI_HOST *)dev_id;
	u16 status;
	int end_command;
	int end_transfer;
	u32 flags;

	end_command = 0;
	end_transfer = 0;

	status = mmcsd_regs->mmc_st0;
	if (status == 0) {
		return IRQ_HANDLED;
	}

	//printk("dspcomm: dspcomm_irq[0x%08x]\n", status);

#if 0
	if( status & MMCSD_EVENT_EOFCMD				) printk("EOFCMD ");
	if( status & MMCSD_EVENT_READ				) printk("READ ");
	if( status & MMCSD_EVENT_WRITE 				) printk("WRITE ");
	if( status & MMCSD_EVENT_ERROR_CMDCRC		) printk("ERROR_CMDCRC ");
	if( status & MMCSD_EVENT_ERROR_DATACRC 		) printk("ERROR_DATACRC ");
	if( status & MMCSD_EVENT_ERROR_CMDTIMEOUT 	) printk("ERROR_CMDTIMEOUT ");
	if( status & MMCSD_EVENT_ERROR_DATATIMEOUT 	) printk("ERROR_DATATIMEOUT ");
	if( status & MMCSD_EVENT_CARD_EXITBUSY 		) printk("CARD_EXITBUSY ");
	if( status & MMCSD_EVENT_BLOCK_XFERRED 		) printk("BLOCK_XFERRED ");
	printk("\n");
#endif

#ifdef SD_DMA_ENABLE
	if(status & MMCSD_EVENT_BLOCK_XFERRED && mmcsd_host->dma_on )		
	{
		dspcomm_abort_dma( DAVINCI_MMC_DATADIR_READ );
		//dspcomm_release_dma_channels();			
		mmcsd_host->dma_on = 0;
		complete(&dspcomm_dma_completion);		
		//printk("irq dma done!!\n");
	}
#endif
				
	if( status & MMCSD_EVENT_ERROR_DATACRC 		) printk("ERROR_DATACRC \n");
	if( status & MMCSD_EVENT_ERROR_CMDTIMEOUT 	) printk("ERROR_CMDTIMEOUT \n");
	if( status & MMCSD_EVENT_ERROR_DATATIMEOUT 	) printk("ERROR_DATATIMEOUT \n");

	//dspcomm_abort_dma( DAVINCI_MMC_DATADIR_READ );		
	return IRQ_HANDLED;
}

static void davinci_mmc_check_status(u32 data)
{
	MMCSD_DAVINCI_HOST *host = (MMCSD_DAVINCI_HOST *)data;	
	static unsigned int dspcomm_timer_cnt = 0;
	
#if 0
	//printk(KERN_WARNING "dspcomm: test\n");
#endif

	++dspcomm_timer_cnt;
	schedule_work(&dspcomm_bh); 		
	mod_timer(&host->timer, jiffies + HZ/4);		
	//mod_timer(&host->timer, jiffies + HZ/15);			
	if( dspcomm_timer_cnt % 32  == 0) 
	{
		printk("dspcomm timer_cnt[%d] dma[%d]\n", dspcomm_timer_cnt, mmcsd_host->dma_on );
	}
	
	
}

static void workq_dspcomm_bh(void *param)
{
	int i = 0;	
		
#if 0		
{	
	static u32 mmc_tmp_dat[16] = {0,};
		
	++mmc_tmp_dat[0];
	++mmc_tmp_dat[1];

	SD_write( 0x00000404, mmc_tmp_dat, 8);	
}	
#endif

#if 0
{
	char buff[32] = {0,};
	
	SD_read( 0x800, buff, 32);		
	
	for(i=0; i<16; i++)
		printk("%02x%s", buff[i], (i==7) ? " ": "" );	
	
	printk(	"\n");
}
#endif
	
	for (i=0; i < NF_DSPCOMM_MAX_DEV; i++) {
		
		if( dspcomm_dev[i].rxq_len >0){
			wake_up_interruptible(&dspcomm_dev[i].wait_rxq);
			//printk("wakeup[%d][%d][%d]\n",i,  dspcomm_dev[i].dsp_id,  dspcomm_dev[i].ch);
		}
		if( dspcomm_dev[i].txq_len >0){
			wake_up_interruptible(&dspcomm_dev[i].wait_txq);
		}

	}		
	//consistent_sync(rx_tmp_buff, NF_DSPCOMM_TMP_BUFF_SIZE, DMA_FROM_DEVICE);
	//dm647_read( 0, 0xa1fc00, mmc_tmp_buff, 1024 );
	//printk(KERN_WARNING "dspcomm: %d %d\n", mmc_tmp_buff[0], mmc_tmp_buff[1] );		
} 

static void init_mmcsd_host(void)
{
			
	/* CMD line portion is diabled and in reset state */
	mmcsd_regs->mmc_ctl |= 0x1;

	/* DAT line portion is diabled and in reset state */
	mmcsd_regs->mmc_ctl |= (1 << 1);
	udelay(10);

	mmcsd_regs->mmc_clk = 0x0;
	mmcsd_regs->mmc_clk |= (1 << 8);

	mmcsd_regs->mmc_tor = 0;		// 타임아웃 기능은 안씀
	mmcsd_regs->mmc_tod = 0;

	mmcsd_regs->mmc_ctl &= ~(0x1);
	mmcsd_regs->mmc_ctl &= ~(1 << 1);
	
	udelay(10);
}


static void __exit dspcomm_cleanup_module (void)
{

	int i;
	
	if( mmcsd_clkp ) {
		clk_unuse(mmcsd_clkp);
		clk_disable(mmcsd_clkp); 
	}
				
	unregister_chrdev(dspcomm_major, DRV_NAME);	
	
	if(mmcsd_host)
	{
		del_timer(&mmcsd_host->timer);		
		
		if(mmcsd_host->irq)
			free_irq(mmcsd_host->irq, mmcsd_host);
		
		kfree(mmcsd_host);	
	}
	
	if( dspcomm_dev ) {

	    for (i=0; i < NF_DSPCOMM_MAX_DEV; i++) {
#if 0
			printk("dma_free_coherent [%d] [%x][%x]\n",i ,
					dspcomm_dev[i].tx_tmp_buff, 
					dspcomm_dev[i].rx_tmp_buff);
#endif 			
			if(dspcomm_dev[i].tx_tmp_buff)
			{
				dma_free_coherent( NULL, NF_DSPCOMM_TMP_BUFF_SIZE,
									dspcomm_dev[i].tx_tmp_buff, 
									dspcomm_dev[i].tx_tmp_phys );
			}
	
			if(dspcomm_dev[i].rx_tmp_buff)
			{
				dma_free_coherent( NULL, NF_DSPCOMM_TMP_BUFF_SIZE,
									dspcomm_dev[i].rx_tmp_buff, 
									dspcomm_dev[i].rx_tmp_phys );
			}			

		}

		kfree(dspcomm_dev);	
	}

	dspcomm_abort_dma( DAVINCI_MMC_DATADIR_READ );
	dspcomm_release_dma_channels();
			
	remove_proc_entry( "dspcomm", NULL);
	
	
#ifdef MODULE
	printk(KERN_INFO "dspcomm: ITXSecurity NF COMMunication Driver unloaded\n");
#endif

}

static int __init dspcomm_init_module (void)
{
	int r,i;
	
	struct clk *clkp = NULL; 

	printk("%s driver insmod\n", __FUNCTION__);
	printk("%s %s\n", __FUNCTION__, version.rcsversion );
	printk("%s %s\n", __FUNCTION__, version.rcstime);
		
	LOCK_INIT;
	
	r = register_chrdev(dspcomm_major, DRV_NAME, &dspcomm_fops);	
    if (r < 0) {
        printk(KERN_WARNING "dspcomm: can't get major %d\n", dspcomm_major);
        return r;
    }

    if (dspcomm_major == 0) dspcomm_major = r; /* dynamic */

	mmcsd_regs = (volatile MMCSD_REGS_BASE *)IO_ADDRESS(MMCSD_REGS_BASE_ADDR);	

	init_mmcsd_host();
	
	clkp = clk_get(NULL, "MMCSDCLK0"); 
	if (clkp != NULL) { 		
		mmcsd_clkp = clkp;
		clk_use(mmcsd_clkp); 
		clk_enable(mmcsd_clkp); 
		mmcsd_input_clk = clk_get_rate(mmcsd_clkp);
		
	}else{		
		r = -ENODEV; goto fail;
	}
	
	mmcsd_host = kmalloc(sizeof(MMCSD_DAVINCI_HOST), GFP_KERNEL);
	if (!mmcsd_host) {
		r = -ENOMEM; goto fail;		
	}
	memset( mmcsd_host, 0x00, sizeof(MMCSD_DAVINCI_HOST));

	dspcomm_acquire_dma_channels( mmcsd_host );
	init_completion( &dspcomm_dma_completion );
	mmcsd_host->dma_on = 0;
	
	/* Create the /proc entry */
    dspcomm_proc_entry = create_proc_read_entry("dspcomm", 0, NULL, proc_fxn, NULL);

	memset(&dspcomm_bh_param, 0, sizeof(NF_DSPCOMM_BH_PARAM));	
	INIT_WORK(&dspcomm_bh, (void (*)(void *))workq_dspcomm_bh, &dspcomm_bh_param);  
	

	// IRQ 등록
	r = request_irq(MMCINT_INTERRUPT, dspcomm_irq, 0, DRV_NAME, mmcsd_host);
	if(r)
		goto fail;

	mmcsd_host->irq = MMCINT_INTERRUPT;
	
	/**************************************************************************/
	/* dsp 통신 큐 구조체 가져오기 */
	/**************************************************************************/
	printk(KERN_INFO "dspcomm: get  dspcomm_dsp\n");	
	memset( dspcomm_dsp, 0x00, sizeof(NF_DSPCOMM_DSPSIDE)*NF_DSPCOMM_MAX_DSP );
	for(i=0; i<NF_DSPCOMM_MAX_DSP; i++ )
	{
		DspMonObj_t tmp, *ptmp;		
		NF_DSPCOMM_DSPSIDE *pdcomm;
		char ver[128];		
		int j;

		// dsp run 상태 정보 보기
		memset( ver, 0x00, sizeof(ver));
		dm647_read( i, NF_DSPCOMM_VERSION_ADDR, (u32 *)ver, sizeof(ver) );

		// dsp run 상태 정보 보기
		memset( &tmp, 0x00, sizeof(tmp));
		dm647_read( i, NF_DSPCOMM_MON_ADDR, (u32 *)&tmp, sizeof(DspMonObj_t) );

		ptmp = &tmp;
		
		printk("dsp_id[%d] progress[%x] disp_cnt[%d] ver[%s]\n",
					i , ptmp->progress, ptmp->display_cnt, ver);
					
		printk("          dis_underrun[%d] dis_swap_err[%d] dis_recfg_err[%d]\n",
						ptmp->dis_underrun, ptmp->dis_swap_err, ptmp->dis_recfg_err );
							
		for(j=0; j<8; j++ )
		{		
			printk("ch[%d] %d %d %d  %d %d  %d %d %d  %d %d %d  %d %d %d %d\n", j, 
						ptmp->sys_cnt[j].cap_cnt, ptmp->sys_cnt[j].cap_skip, 
						ptmp->sys_cnt[j].cap_exceed,
						ptmp->sys_cnt[j].live_post_fail, ptmp->sys_cnt[j].live_queued,
						ptmp->sys_cnt[j].enc_cnt, ptmp->sys_cnt[j].enc_post_fail, 
						ptmp->sys_cnt[j].enc_queued, 							
						ptmp->sys_cnt[j].md_cnt, ptmp->sys_cnt[j].md_post_fail, ptmp->sys_cnt[j].md_queued,
						ptmp->sys_cnt[j].cap_overrun, ptmp->sys_cnt[j].cap_short_fd,
						ptmp->sys_cnt[j].cap_swap_err, ptmp->sys_cnt[j].cap_recfg_err );
		}
		printk("\n");
		
					
		dm647_read( i, NF_DSPCOMM_DSP_ADDR, (u32 *)&dspcomm_dsp[i], 
						sizeof(NF_DSPCOMM_DSPSIDE) );

		pdcomm = &dspcomm_dsp[i];
		
		printk("ver[%x] dsp_id[%d] rx_cnt[%d] tx_cnt[%d]\n",
							pdcomm->version, pdcomm->dsp_id, 
							pdcomm->rx_channel_count,
							pdcomm->tx_channel_count  );

		for(j=0; j<NF_DSPCOMM_MAX_CHAN; j++ )
		{		

			if(pdcomm->rx_queue_len[j] > 0 || pdcomm->tx_queue_len[j] > 0)
			{
				printk("[%2d] rx a[%8x](%6x) h[%8x] t[%8x]\n", j,
								pdcomm->rx_queue_addr[j], 
								pdcomm->rx_queue_len[j], 
								pdcomm->rx_queue_head[j], 
								pdcomm->rx_queue_tail[j] 	);	
			
				printk("     tx a[%8x](%6x) h[%8x] t[%8x]\n", 
								pdcomm->tx_queue_addr[j], 
								pdcomm->tx_queue_len[j], 
								pdcomm->tx_queue_head[j], 
								pdcomm->tx_queue_tail[j] 	);		
			}
		}
		printk("\n");
		
	}	

	printk(KERN_INFO "dspcomm: alloc dspcomm_dev\n");	
	dspcomm_dev = kmalloc(sizeof(NF_DSPCOMM_DEV)*NF_DSPCOMM_MAX_DEV , GFP_KERNEL);
	if( dspcomm_dev == NULL )
	{
		r = -ENOMEM; goto fail;
	}
	memset(dspcomm_dev, 0x00, sizeof(NF_DSPCOMM_DEV)*NF_DSPCOMM_MAX_DEV );
	
	for (i=0; i < NF_DSPCOMM_MAX_DEV; i++) {
		
		dspcomm_dev[i].dsp_id = i/NF_DSPCOMM_MAX_CHAN;
		dspcomm_dev[i].ch = i%NF_DSPCOMM_MAX_CHAN;
		
		sema_init(&dspcomm_dev[i].sem, 1);
		init_waitqueue_head(&dspcomm_dev[i].wait_txq);
		init_waitqueue_head(&dspcomm_dev[i].wait_rxq);

		dspcomm_dev[i].txq_len = TX_QSIZE( dspcomm_dev[i].dsp_id, dspcomm_dev[i].ch );
		dspcomm_dev[i].rxq_len = RX_QSIZE( dspcomm_dev[i].dsp_id, dspcomm_dev[i].ch );

		if( dspcomm_dev[i].txq_len > 0 )
		{
			dspcomm_dev[i].tx_tmp_buff 
				= dma_alloc_coherent(NULL,
										NF_DSPCOMM_TMP_BUFF_SIZE,
										&dspcomm_dev[i].tx_tmp_phys,
										GFP_KERNEL | GFP_DMA);

			if(dspcomm_dev[i].tx_tmp_buff == NULL )
			{
				r = -ENOMEM; goto fail;
			}
			memset(dspcomm_dev[i].tx_tmp_buff, 0x00, NF_DSPCOMM_TMP_BUFF_SIZE);
		}
									
		if( dspcomm_dev[i].rxq_len > 0 )
		{
			dspcomm_dev[i].rx_tmp_buff 
				= dma_alloc_coherent(NULL,
									NF_DSPCOMM_TMP_BUFF_SIZE, 
									&dspcomm_dev[i].rx_tmp_phys,									
									GFP_KERNEL | GFP_DMA);
		
			if(dspcomm_dev[i].rx_tmp_buff == NULL )
			{
				r = -ENOMEM; goto fail;
			}
			
			memset(dspcomm_dev[i].rx_tmp_buff, 0x00, NF_DSPCOMM_TMP_BUFF_SIZE);
			dspcomm_dev[i].rx_tmp_pos = dspcomm_dev[i].rx_tmp_buff;
			dspcomm_dev[i].rx_tmp_len = 0;
			
		}
#if 0
		printk("[%8x][%8x] [%8x][%8x]\n", 
			dspcomm_dev[i].txq_len,dspcomm_dev[i].rxq_len,
			dspcomm_dev[i].tx_tmp_buff, dspcomm_dev[i].rx_tmp_buff	);
#endif
		
	}	

#if 0
{
	
	int i = 0;
	int j = 0;
	u32 temp1, temp2;
	u32 test_addr = 0xe7900000; //(NF_DSPCOMM_DSP_ADDR + (3*4));
	
	dm647_write_reg(0, test_addr	, 0 );
	dm647_write_reg(0, test_addr+4	, 0 );
	
	for(i=1; i<0xffffff;i++)
	{				
		for(j=0; j<256; j++)
		{			
			temp1=temp2=0;
			dm647_write_reg(0, test_addr	, i );		
				
			temp1 = dm647_read_reg(0, test_addr   );			
			temp2 = dm647_read_reg(0, test_addr+4 );
			
			if(temp1 == temp2 || i != temp1)
			{
				printk("0 [%d] [%d][%d]\n", i, temp1, temp2);
				while(1);
			}

			temp1=temp2=0;
			dm647_write_reg(1, test_addr	, i );		
				
			temp1 = dm647_read_reg(1, test_addr   );			
			temp2 = dm647_read_reg(1, test_addr+4 );
			
			if(temp1 == temp2 || i != temp1)
			{
				printk("1 [%d] [%d][%d]\n", i, temp1, temp2);
				while(1);
			}

		}		
		if(i%128==0) printk("[0x%08x] [%d]\n",test_addr, i);
	}		
}
#endif

	printk(KERN_INFO "dspcomm: SD_BUSY_GPIO[%d]\n", mmcsd_busy_gpio);	
	printk(KERN_INFO "dspcomm: init_timer\n");	

	// timer 등록
	init_timer(&mmcsd_host->timer);
	mmcsd_host->timer.data = (u32)mmcsd_host;
	mmcsd_host->timer.function = davinci_mmc_check_status;
	mmcsd_host->timer.expires = jiffies + HZ;
	add_timer(&mmcsd_host->timer);

 				
#ifdef MODULE
	printk(KERN_INFO "dspcomm: ITXSecurity NF COMMunication Driver loaded\n");
#endif

	return r;
		
fail:
	dspcomm_cleanup_module();
	return r;	
}

module_init(dspcomm_init_module);
module_exit(dspcomm_cleanup_module);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("ITXSecurity NF COMMunication Driver");
MODULE_AUTHOR("Song-Nam Bae choissi@itxsecurity.com");

