#ifndef _NF_DSPCOMM_H_
#define _NF_DSPCOMM_H_

#include "nf_dspcomm_ioctl.h"

#define DRV_NAME	"dspcomm"
#define DRV_VERSION	"0.0.0.1"

#ifndef DSPCOMM_MAJOR
	#define DSPCOMM_MAJOR 251  /* dynamic major by default */
#endif

#define DSP(dev)			((MINOR(dev) & 0x10) >> 4)	//DSP #
#define TYPE(dev)			((MINOR(dev) & 0x8) >> 3)   //0~7 msg, 8~15 direct
#define CHANNEL(dev) 		(MINOR(dev) & 0xF) 

#define DSPCOMM_INDEX(d,c)	((d<<4)|c)

//#define DSPCOMM_ALLOC(b,p)	allocator_allocate_dma(b,p)
//#define DSPCOMM_FREE(a)		allocator_free_dma(a)

/* MMCSD Init clock in Hz in opendain mode */
#define MMCSD_INIT_CLOCK 		(200000)
#define MMCINT_INTERRUPT    	IRQ_MMCINT
#define MMCSD_REGS_BASE_ADDR  	DAVINCI_MMC_SD_BASE
#define TCINTEN 				(0x1<<20)

#define MULTIPILER_TO_HZ 		(1)

//#define SD_BLOCK_SIZE	(32*8)
#define SD_BLOCK_SIZE	(1024)
#define SD_FIFO_SIZE	(32)
#define SD_BUSY_GPIO	(5)
#define TIMEOUT_CNT		(0xfffff)

#define NF_DSPCOMM_TMP_BUFF_SIZE	(SD_BLOCK_SIZE*127)
//#define NF_DSPCOMM_TMP_BUFF_SIZE	(SD_BLOCK_SIZE*63)

typedef struct _NF_DSPCOMM_DSPSIDE_T {

	unsigned int	version;
	unsigned int	dsp_id;
	unsigned int	signal_type;		//0:PAL(1),NTSC(0)
	unsigned int	reserved[5];								// 8
	
	unsigned int	rx_channel_count;
	unsigned int	rx_reserved[3];								// 12
	unsigned int	rx_queue_len[NF_DSPCOMM_MAX_CHAN];			// 28
	unsigned int	rx_queue_addr[NF_DSPCOMM_MAX_CHAN];			// 44
	
	unsigned int	tx_channel_count;
	unsigned int	tx_reserved[3];								// 48
	unsigned int	tx_queue_len[NF_DSPCOMM_MAX_CHAN];			// 64
	unsigned int	tx_queue_addr[NF_DSPCOMM_MAX_CHAN];			// 80                                        
		
	unsigned int	rx_queue_head[NF_DSPCOMM_MAX_CHAN];			// 96	dm6446 write
	unsigned int	tx_queue_tail[NF_DSPCOMM_MAX_CHAN];			// 112  dm6446 write
	unsigned int	rx_queue_tail[NF_DSPCOMM_MAX_CHAN];			// 128	dm647 write
	unsigned int	tx_queue_head[NF_DSPCOMM_MAX_CHAN];			// 144  dm647 write
	
}NF_DSPCOMM_DSPSIDE ;

#define STAT_SAMPLE_SEC 	16;

typedef struct _NF_DSPCOMM_STAT_T {	
	unsigned int	open_cnt;
	unsigned int	close_cnt;
	
	unsigned int	read_ddma_cnt;
	unsigned int	read_ddma_kbyte;
		
	unsigned int	read_cnt;
	unsigned int	read_qsize_cnt;	
	unsigned int	read_wait_cnt;
	unsigned int	read_qbuf_cnt;
	unsigned int	read_kbyte;
	unsigned int	read_kbyte_snap;
		
	unsigned int	write_cnt;
	unsigned int	write_qsize_cnt;	
	unsigned int	write_wait_cnt;
	unsigned int	write_qbuf_cnt;
	unsigned int	write_kbyte;	
	unsigned int	write_kbyte_snap;	
} NF_DSPCOMM_STAT;

typedef struct _NF_DSPCOMM_DEV_T {	
	unsigned char *tx_tmp_buff;
	dma_addr_t    tx_tmp_phys;
	
	unsigned char	*rx_tmp_buff;
	dma_addr_t		rx_tmp_phys;	
	
	unsigned char	*rx_tmp_pos;
	unsigned int 	rx_tmp_len;
		
	wait_queue_head_t wait_txq;
	wait_queue_head_t wait_rxq;
	
	unsigned int dsp_id;
	unsigned int ch;
	unsigned int direct_dma;
	
	unsigned long long last_jiffies_64;
	unsigned long last_rxq_len;
			
	unsigned int txq_len;
	unsigned int rxq_len;
	
	NF_DSPCOMM_STAT	stat;
		
	unsigned int usage;       /* lock the device while using it */
	struct semaphore sem;     /* Mutual exclusion semaphore */	
} NF_DSPCOMM_DEV;

typedef struct _NF_DSPCOMM_BH_PARAM_T {
	NF_DSPCOMM_DEV *dcomm_dev;
	u32	intr_status;
} NF_DSPCOMM_BH_PARAM;

/**************************************************************************\
* Register Overlay Structure
\**************************************************************************/

typedef struct _MMCSD_REGS_BASE_T{
	volatile unsigned short mmc_ctl;
	volatile unsigned char rsvd0[2];
	volatile unsigned short mmc_clk;
	volatile unsigned char rsvd1[2];
	volatile unsigned short mmc_st0;
	volatile unsigned char rsvd2[2];
	volatile unsigned short mmc_st1;
	volatile unsigned char rsvd3[2];
	volatile unsigned short mmc_im;
	volatile unsigned char rsvd4[2];
	volatile unsigned short mmc_tor;
	volatile unsigned char rsvd5[2];
	volatile unsigned short mmc_tod;
	volatile unsigned char rsvd6[2];
	volatile unsigned short mmc_blen;
	volatile unsigned char rsvd7[2];
	volatile unsigned short mmc_nblk;
	volatile unsigned char rsvd8[2];
	volatile unsigned short mmc_nblc;
	volatile unsigned char rsvd9[2];
	volatile unsigned int mmc_drr;
	volatile unsigned int mmc_dxr;
	volatile unsigned int mmc_cmd;
	volatile unsigned int mmc_arghl;
	volatile unsigned int mmc_rsp01;
	volatile unsigned int mmc_rsp23;
	volatile unsigned int mmc_rsp45;
	volatile unsigned int mmc_rsp67;
	volatile unsigned short mmc_drsp;
	volatile unsigned char rsvd10[2];
	volatile unsigned short mmc_etok;
	volatile unsigned char rsvd11[2];
	volatile unsigned short mmc_cidx;
	volatile unsigned char rsvd12[2];
	volatile unsigned short mmc_ckc;
	volatile unsigned char rsvd13[2];
	volatile unsigned short mmc_torc;
	volatile unsigned char rsvd14[2];
	volatile unsigned short mmc_todc;
	volatile unsigned char rsvd15[2];
	volatile unsigned short mmc_blnc;
	volatile unsigned char rsvd16[2];
	volatile unsigned short sdio_ctl;
	volatile unsigned char rsvd17[2];
	volatile unsigned short sdio_st0;
	volatile unsigned char rsvd18[2];
	volatile unsigned short sdio_en;
	volatile unsigned char rsvd19[2];
	volatile unsigned short sdio_st;
	volatile unsigned char rsvd20[2];
	volatile unsigned short mmc_fifo_ctl;
} MMCSD_REGS_BASE;

/*
 * Command types
 */
#define DAVINCI_MMC_CMDTYPE_BC			0
#define DAVINCI_MMC_CMDTYPE_BCR			1
#define DAVINCI_MMC_CMDTYPE_AC			2
#define DAVINCI_MMC_CMDTYPE_ADTC		3

#define EDMA_MAX_LOGICAL_CHA_ALLOWED	1

#define DAVINCI_MMC_DATADIR_READ		0
#define DAVINCI_MMC_DATADIR_WRITE		1

typedef struct _MMCSD_EDMA_CH_T{
	unsigned char cnt_chanel;
	unsigned int chanel_num[EDMA_MAX_LOGICAL_CHA_ALLOWED];
} MMCSD_EDMA_CH;

typedef struct _MMCSD_DAVINCI_HOST_T {

	volatile int initialized;
	volatile int suspended;
	
	volatile int dma_on;
	volatile int dma_error;

	struct device *dev;
	
	volatile unsigned char id;
	
	struct clk *clk;
	volatile u32 base;
	volatile int irq;

	struct timer_list timer;
	
	
} MMCSD_DAVINCI_HOST;

typedef struct _MMCSD_CONFIG_DEF_T {
	unsigned short rw_threshold;
	unsigned short use_dma;
	unsigned short use_4bit_mode;
} MMCSD_CONFIG_DEF;

typedef enum _MMCSD_EVENT_E {
	MMCSD_EVENT_EOFCMD				= (1 << 2),
	MMCSD_EVENT_READ				= (1 << 10),
	MMCSD_EVENT_WRITE 				= (1 << 9),
	MMCSD_EVENT_ERROR_CMDCRC		= (1 << 7),
	MMCSD_EVENT_ERROR_DATACRC 		= ((1 << 6) | (1 << 5)),
	MMCSD_EVENT_ERROR_CMDTIMEOUT 	= (1 << 4),
	MMCSD_EVENT_ERROR_DATATIMEOUT 	= (1 << 3),
	MMCSD_EVENT_CARD_EXITBUSY 		= (1 << 1),
	MMCSD_EVENT_BLOCK_XFERRED 		= (1 << 0)
} MMCSD_EVENT_E;

#define MMCSD_EVENT_TIMEOUT_ERROR \
			(MMCSD_EVENT_ERROR_DATATIMEOUT | MMCSD_EVENT_ERROR_CMDTIMEOUT )
#define MMCSD_EVENT_CRC_ERROR \
			(MMCSD_EVENT_ERROR_DATACRC | MMCSD_EVENT_ERROR_CMDCRC)
#define MMCSD_EVENT_ERROR \
			(MMCSD_EVENT_TIMEOUT_ERROR | MMCSD_EVENT_CRC_ERROR)
 

#define MMCSD_RSPNONE       (0x0000u)
#define MMCSD_RSP1          (0x0200u)
#define MMCSD_RSP2          (0x0400u)
#define MMCSD_RSP3          (0x0600u)
#define MMCSD_RSP4          MMCSD_RSP1
#define MMCSD_RSP5          MMCSD_RSP1
#define MMCSD_RSP6          MMCSD_RSP1

#define MMCSD_CMD17         (0x0011u)
#define MMCSD_CMD18         (0x0012u)
#define MMCSD_CMD24         (0x0018u)
#define MMCSD_CMD25         (0x0019u)

#define MMCSD_READ_SINGLE_BLOCK               (MMCSD_CMD17 | MMCSD_RSP1 )
#define MMCSD_READ_MULTI_BLOCK                (MMCSD_CMD18 | MMCSD_RSP1 )
#define MMCSD_WRITE_SINGLE_BLOCK              (MMCSD_CMD24 | MMCSD_RSP1 )/*| MMC_BSYEXP)*/
#define MMCSD_WRITE_MULTI_BLOCK               (MMCSD_CMD25 | MMCSD_RSP1 )/*| MMC_BSYEXP)*/

// fpga address
#define	AHPIW_CON		0x00000000
#define	AHPIW_ADATA		0x00000002 // Autoincrement address
#define	AHPIW_ADDR		0x00000004 
#define	AHPIW_FDATA		0x00000006 // fixed address

#define	AHPIR_CON		0x00000000
#define	AHPIR_ADATA		0x00000002
#define	AHPIR_ADDR		0x00000004
#define	AHPIR_FDATA		0x00000006

#define	BHPIW_CON		0x00000100
#define	BHPIW_ADATA		0x00000102 // Autoincrement address
#define	BHPIW_ADDR		0x00000104 
#define	BHPIW_FDATA		0x00000106 // fixed address
                    	
#define	BHPIR_CON		0x00000180
#define	BHPIR_ADATA		0x00000182
#define	BHPIR_ADDR		0x00000184
#define	BHPIR_FDATA		0x00000186

#define OAHPIW_CON		0x00000200
#define	OAHPIW_ADATA	0x00000202
#define	OAHPIW_ADDR		0x00000204
#define	OAHPIW_FDATA	0x00000206

#define OAHPIR_CON      0x00000280
#define OAHPIR_ADATA    0x00000282
#define OAHPIR_ADDR     0x00000284
#define OAHPIR_FDATA    0x00000286

#define OBHPIW_CON      0x00000300
#define OBHPIW_ADATA    0x00000302
#define OBHPIW_ADDR     0x00000304
#define OBHPIW_FDATA    0x00000306

#define OBHPIR_CON      0x00000380
#define OBHPIR_ADATA    0x00000382
#define OBHPIR_ADDR     0x00000384
#define OBHPIR_FDATA    0x00000386

#define OCHPIW_CON      0x00000400
#define OCHPIW_ADATA    0x00000402
#define OCHPIW_ADDR     0x00000404
#define OCHPIW_FDATA    0x00000406

#define OCHPIR_CON      0x00000480
#define OCHPIR_ADATA    0x00000482
#define OCHPIR_ADDR     0x00000484
#define OCHPIR_FDATA    0x00000486

#define ODHPIW_CON      0x00000500
#define ODHPIW_ADATA    0x00000502
#define ODHPIW_ADDR     0x00000504
#define ODHPIW_FDATA    0x00000506

#define ODHPIR_CON      0x00000580
#define ODHPIR_ADATA    0x00000582
#define ODHPIR_ADDR     0x00000584
#define ODHPIR_FDATA    0x00000586

#define PANNEL_F		0x00000800	
#define PANNEL_FKEY		0x00000800	// 8 bytes
#define PANNEL_FLED		0x00000804	// 8 bytes

#define PANNEL_R		0x00000808
#define PANNEL_RSR		0x00000808	// 3 bytes
#define PANNEL_RAL		0x0000080c	// 2 bytes

#define REMOCON			0x00000900	// 16 bytes
//#define SYSTEM_CTL	0x00000900	// 3 bytes
#define PTZ_UART		0x00000A00	// 22 bytes

#define ANALOG_SPOT		0x00000b00	// 2 byte

#define CLOCK_CTL		0x00000C00	// 2 byte
#define NTSC_PAL		0x00000C02	// 2 byte
#define VGA				0x00000C04	// 2 byte
#define RESET			0x00000C06	// 2 byte
#define FAN_CTL			0x00000C08	// 2 byte
#define INT_STATUS1		0x00000C0A	// 2 byte
#define INT_STATUS2		0x00000C0C	// 2 byte

typedef struct _DebugSysCntObj_t{ 
   u32   cap_cnt; 
   u32   cap_skip; 
   u32   cap_exceed; 
   
   u32   live_post_fail; 
   u32   live_queued; 
   
   u32   enc_cnt; 
   u32   enc_post_fail; 
   u32   enc_queued; 
   
   u32	 md_cnt;
   u32   md_post_fail;    
   u32   md_queued;    
   
   u32	 ss_cnt;
   u32   ss_post_fail;    
   u32   ss_queued;       
   
   u32	cap_overrun;		/* overrun detected */ 
   u32	cap_short_fd;		/* short-field detected */ 
   u32	cap_swap_err;		/* ??? in drv. */ 
   u32	cap_recfg_err;		/* EDMA re-configure failed. */ 
   u32	cap_toolate[5];		/* ??? in drv. */
   
}DebugSysCntObj_t; 

typedef struct _DebugQueCntObj_t{ 
   u32   full; 
   u32   non_aligned; 
}DebugQueCntObj_t; 

typedef struct _DspMonObj_t{ 
   u32	progress; 
   u32	display_cnt; 

   u32	dis_underrun; 
   u32	dis_toolate[5]; 
   u32	dis_swap_err;      /* ??? in drv. */ 
   u32	dis_recfg_err;      /* EDMA re-configure failed. */    
      
   DebugSysCntObj_t	sys_cnt[8]; /*MAX_CHAN_PER_DSP:8*/ 
   DebugQueCntObj_t	tx_q_cnt[4];  
   DebugQueCntObj_t	rx_q_cnt[4];
   
}DspMonObj_t;

typedef struct _DspMonObj_t	NF_DSPCOMM_DSPMON;

#endif
