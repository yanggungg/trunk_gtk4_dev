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

#include <linux/sched.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/interrupt.h>
#include <linux/device.h>
#include <linux/spinlock.h>
#include <asm/io.h>
#include <linux/fs.h>
#include <linux/mm.h>
#include <linux/memory.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <mach/hardware.h>
#include <linux/irq.h>
#include <asm/hardware/edma.h>
#include <linux/types.h>
#include <asm/uaccess.h>
#include <asm/cacheflush.h>
#include <linux/completion.h>
#include <linux/vermagic.h>
#include <plat/dma.h>
#include <linux/version.h>
#include <linux/dma-mapping.h>
#include "nfedma_drv.h"

/* Profiling
    1. CPU copy
        nocache->nocache: 43MB/sec
        cache-cache: 1183MB/sec
        wc(write combine) -> wc : 43MB/sec
        cache-wc: 1161MB/sec
        cache-nocache: 517MB/sec
        wc-cache: 49MB/sec
        nocache-cache: 49MB/sec
*/

//FIXME FIXME FIXME FIXME FIXME: memory_base, nocache_memory_base option 
#define MEMORY_BASE         0x80000000
#define CMEM_START_ADDR     0x8B000000
#define CMEM_END_ADDR       0x8D000000
#define NOCACHE_MEMORY_BASE 0x8D000000 //CMEM end address. depend on platform !!!


static unsigned int cmem_start_addr = CMEM_START_ADDR;
static unsigned int cmem_end_addr = CMEM_END_ADDR;
module_param(cmem_start_addr, int, 0);
module_param(cmem_end_addr, int, 0);

MODULE_PARM_DESC(cmem_start_addr, "CMEM start addr");
MODULE_PARM_DESC(cmem_end_addr, "CMEM end addr");


#define MODULE_NAME  "NFEDMA"
#define MODULE_VENDOR		"ITX security"
#define DOT					"."

#define MODULE_MAJOR		"2"
#define MODULE_MINOR		"01"
#define MODULE_BUILD		"002"

#define NFEDMA_MAJOR	0
#define NFEDMA_NAME	"nfedma"
#define NFEDMA_DRV_VERSION "0.0.0.2"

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

/* NF Module header */
MODULE_AUTHOR("Dong-uk Park ugie@itxsecurity.com");
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("NF EDMA control driver");




/* object handle */
typedef struct NFDEV_EdmaObj {
	int dma_chan;
	struct completion wq;		
    void *src_addr;
    void *dst_addr;
	int is_dma_init:1;
}NFDEV_EdmaObj;
typedef NFDEV_EdmaObj *NFDEV_EdmaHandle;




static int nf_major = NFEDMA_MAJOR;


static unsigned long _kaddr_highmemory_base = 0;
static int _init = 1;
int nfedma_open(struct inode *inode, struct file *filp)
{
	/* Lock the module */
	if (!try_module_get(THIS_MODULE)) {
		printk("Failed to get module\n");
		return -ESTALE;
	}

    if(_init)
    {
       _kaddr_highmemory_base = ioremap_cached((unsigned int)cmem_start_addr, 
                                                (unsigned int)(cmem_end_addr - cmem_start_addr));
   //     _kaddr_highmemory_base = ioremap_cached((unsigned int)high_memory-PAGE_OFFSET + MEMORY_BASE, 
 //       _kaddr_highmemory_base = ioremap_nocache((unsigned int)high_memory-PAGE_OFFSET + MEMORY_BASE, 
 //       _kaddr_highmemory_base = ioremap_wc((unsigned int)high_memory-PAGE_OFFSET + MEMORY_BASE, 
 //                                               NOCACHE_MEMORY_BASE - ((unsigned int)high_memory-PAGE_OFFSET + MEMORY_BASE));


       printk("cmem_start_addr = %08x\n", cmem_start_addr);
       printk("cmem_end_addr = %08x\n", cmem_end_addr);

        _init = 0;
    }

	filp->private_data = kmalloc(sizeof(NFDEV_EdmaObj), GFP_KERNEL);	
	if(filp->private_data==NULL)	{
		printk("No memory\n");
		return -ENOMEM;
	}

    if(_kaddr_highmemory_base == NULL)
    {
        printk("%s: There is no kernal virt space\n", __FILE__);
		return -ENOMEM;
    }
	return 0;
}

int nfedma_release(struct inode *inode, struct file *filp)
{
	NFDEV_EdmaHandle hEdma = (NFDEV_EdmaHandle)filp->private_data;

	if(hEdma->is_dma_init)
            omap_free_dma(hEdma->dma_chan);
    if(_kaddr_highmemory_base)
        iounmap((unsigned int)cmem_start_addr);
       // iounmap((unsigned int)high_memory-PAGE_OFFSET + MEMORY_BASE);
		
	kfree(hEdma);
	module_put(THIS_MODULE);
	return 0;
}

static void nfedma_dma_irq_handler(int lch, u16 ch_status, void *data)
{
	NFDEV_EdmaHandle hEdma = (NFDEV_EdmaHandle)data;
	if(ch_status == DMA_COMPLETE) {
	//	wake_up_interruptible(&hEdma->wq);
		complete(&hEdma->wq);
	} else {
		printk("Error %d in %s\n",ch_status,  __FUNCTION__);
	}
	return ;
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
int nfedma_ioctl(struct inode *inode, struct file *filp, unsigned int cmd, unsigned long arg)
#else
int nfedma_ioctl(struct file *filp, unsigned int cmd, unsigned long arg)
#endif
{
	NFDEV_EdmaHandle hEdma = filp->private_data;
	int err, size;

	
	if (_IOC_TYPE(cmd) != NFEDMA_IOCTL_MAGIC)	return -EINVAL;
	if (_IOC_NR(cmd) >= NFEDMA_IOCTL_MAXNR)		return -EINVAL;
	
	size = _IOC_SIZE(cmd);
	
	if (size) {
		err = 0;
		if (_IOC_DIR(cmd) & _IOC_READ)
			err = access_ok(VERIFY_WRITE, (void *)arg, size);
		else if (_IOC_DIR(cmd) & _IOC_WRITE)
			err = access_ok(VERIFY_READ, (void *)arg, size);
		if (!err)
			return err;
	}

    if(hEdma == NULL)
    {
        printk("%s: hEdma is NULL\n", __FILE__);
       return -EFAULT;
    }

	switch(cmd)
	{
        case NFEDMA_REQUEST_DMA:
            {
                NFEdmaRequestParam param;
                int dma_ch_out;
                int ret; 

                if(copy_from_user(&param, (NFEdmaRequestParam *)arg, sizeof(NFEdmaRequestParam)))
                    return -EFAULT;

                ret = omap_request_dma(param.dev_id, param.dev_name, 
                            (void *)nfedma_dma_irq_handler, hEdma, 
                            &dma_ch_out);
                if(ret < 0)
                {
                    printk("NFEDMA: request dma fail\n");
                    return -EFAULT;
                }

                hEdma->is_dma_init = 1;
                hEdma->dma_chan = dma_ch_out;
                init_completion(&hEdma->wq);
            }
            break;
    
        case NFEDMA_SET_SRC_PARAM:
            {
                NFEdmaSrcParam param;

                if(hEdma->is_dma_init==0)
                    return -EFAULT;
                if(copy_from_user(&param, (NFEdmaSrcParam *)arg, sizeof(NFEdmaSrcParam)))
                    return -EFAULT;

                hEdma->src_addr = param.src_start;
                omap_set_dma_src_params(hEdma->dma_chan, param.src_port, param.src_amode, param.src_start,
                                        param.src_ei, param.src_fi);
            }
            break;

        case NFEDMA_SET_DST_PARAM:
            {
                NFEdmaDstParam param;

                if(hEdma->is_dma_init==0)
                    return -EFAULT;
                if(copy_from_user(&param, (NFEdmaDstParam *)arg, sizeof(NFEdmaDstParam)))
                    return -EFAULT;

                hEdma->dst_addr = param.dest_start;
                omap_set_dma_dest_params(hEdma->dma_chan, param.dest_port, param.dest_amode, param.dest_start,
                                        param.dst_ei, param.dst_fi);
            }
            break;


        case NFEDMA_SET_TRANSFER_PARAM:
            {
                NFEdmaTransferParam param;

                if(hEdma->is_dma_init==0)
                    return -EFAULT;
                if(copy_from_user(&param, (NFEdmaTransferParam *)arg, sizeof(NFEdmaTransferParam)))
                    return -EFAULT;

                omap_set_dma_transfer_params_ex(hEdma->dma_chan, param.acnt, param.bcnt, param.ccnt,
                                        param.sync_mode, param.dma_trigger, param.src_or_dst_synch, 1/*enable_interrupt*/); 
            }
            break;

        case NFEDMA_START_DMA:
            {
                NFEdmaStartParam param;
                void *kaddr_src;
                void *kaddr_dst;

                if(hEdma->is_dma_init==0)
                    return -EFAULT;
                if(copy_from_user(&param, (NFEdmaStartParam *)arg, sizeof(NFEdmaStartParam)))
                    return -EFAULT;

                if(param.src_cache_flush_size)
                {
                    if((unsigned int)hEdma->src_addr > cmem_start_addr 
                            && (unsigned int)hEdma->src_addr + param.src_cache_flush_size < cmem_end_addr)
                    {

                       // kaddr_src = _kaddr_highmemory_base + ((unsigned int)hEdma->src_addr - ((unsigned int)high_memory-PAGE_OFFSET + MEMORY_BASE));
                        kaddr_src = _kaddr_highmemory_base + ((unsigned int)hEdma->src_addr - ((unsigned int)cmem_start_addr));

#if 1
                        dmac_flush_range(kaddr_src, (void *)((unsigned int)kaddr_src + param.src_cache_flush_size));
#else
                        dmac_map_area((void *)kaddr_src, param.src_cache_flush_size, DMA_BIDIRECTIONAL);
                        outer_flush_range(hEdma->src_addr, hEdma->src_addr + param.src_cache_flush_size);
#endif
                    }
                }
                if(param.dst_cache_flush_size)
                {
                    if((unsigned int)hEdma->dst_addr > cmem_start_addr 
                            && (unsigned int)hEdma->dst_addr + param.dst_cache_flush_size < cmem_end_addr)
                    {

                       // kaddr_dst = _kaddr_highmemory_base + ((unsigned int)hEdma->dst_addr - ((unsigned int)high_memory-PAGE_OFFSET + MEMORY_BASE));
                        kaddr_dst = _kaddr_highmemory_base + ((unsigned int)hEdma->dst_addr - ((unsigned int)cmem_start_addr));
#if 1
                        dmac_flush_range(kaddr_dst, (void *)((unsigned int)kaddr_dst + param.dst_cache_flush_size));
#else
                        dmac_map_area((void *)kaddr_dst, param.dst_cache_flush_size, DMA_BIDIRECTIONAL);
                        outer_flush_range(hEdma->dst_addr, hEdma->dst_addr + param.dst_cache_flush_size);
#endif
                    }
                }
                omap_start_dma(hEdma->dma_chan);
                wait_for_completion_interruptible(&hEdma->wq);
            }
            break;

        case NFEDMA_STOP_DMA:
			if(hEdma->is_dma_init==0)
				return -EFAULT;
            omap_stop_dma(hEdma->dma_chan);
            break;

        case NFEDMA_FREE_DMA:
			if(hEdma->is_dma_init==0)
				return -EFAULT;
            omap_free_dma(hEdma->dma_chan);
            break;

		default:
			return -EFAULT;
    }

	return 0;
}



struct file_operations nfedma_fops = {
//	read: nfedma_read,
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
	.ioctl =  nfedma_ioctl,
#else
	.unlocked_ioctl =  nfedma_ioctl,
#endif
	.open =  nfedma_open,
	.release =  nfedma_release,
};

static void __exit nfedma_cleanup_module(void)
{
	unregister_chrdev(nf_major, NFEDMA_NAME);
}

static int __init nfedma_init_module(void)
{
	int r;
	r = register_chrdev(nf_major, NFEDMA_NAME, &nfedma_fops);
	if ( r < 0 ) {
		printk(KERN_WARNING "nfedma: can't get major %d\n", NFEDMA_MAJOR);
		return r;
	}
	if(!nf_major) {
		nf_major = r;
		printk("NFEDMA: The major %d is aloocated dynamicaly\n", r);
	}

	printk("%s driver loaded %s %s\n", __FUNCTION__, version.rcsversion, version.rcstime);
	
	printk(KERN_INFO "NFEDMA: Intellix Davinci EDMA Chain Dirver\n");
	printk(KERN_INFO "Module author: Dong-uk Park ugie@intellix.co.kr\n");

	return 0;
}

module_init(nfedma_init_module);
module_exit(nfedma_cleanup_module);
