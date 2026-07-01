/* remocon.c
 *
 * Copyright (c) 2010 itx security Co., Ltd. 
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307  USA
 *
 */

#include <linux/version.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/errno.h>
#include <linux/types.h>
#include <linux/fcntl.h>
#include <linux/time.h>
#include <linux/timer.h>
#include <linux/poll.h>
#include <linux/fs.h>
#include <linux/interrupt.h>
#include <linux/poll.h>
#include <linux/jiffies.h>
#include <linux/workqueue.h>
#include <linux/sched.h>
#include <asm/uaccess.h>
#include <asm/io.h>
#include <linux/vermagic.h>
#include <linux/cdev.h>
#include <linux/platform_device.h>

#include <linux/gpio.h>

#if 0
#include "hiir.h"
#endif
#include <itx_hw.h>			// in kernel
#include "remocon.h"
#if 0
#include "../board_pp/board_pp.h"
#endif
#include "itx_common.h"

static dev_t _dev_number;
static struct class *_class_rc = NULL;
static struct cdev _cdev_rc;
static void  *base_irda=0;

#define USE_WORK_QUEUE 1

#define IRDA_WRITEL(Addr, Value)	((*(volatile unsigned int *)(Addr)) = (Value))
#define IRDA_READ(Addr)				(*((volatile int *)(Addr)))

	
static void nf_device_dealloc(void)
{
	unregister_chrdev_region(_dev_number, 1);
	device_destroy(_class_rc, _dev_number);
	class_destroy(_class_rc);

	printk("NF Device Deallocation Complete.\n");
	return;
}
#define ADJUST_REMOCON_TIMING
#define NF_RC_NR                            (RC_ITX_NR)

#define SOFT_REPEAT         0
#define REPEAT_USE_TIMER    0
#define FORCE_RELEASE       1

typedef enum _RC_TYPE_NR_E {
    RC_AVR4816_ITX      = 0,
    RC_SVR4816_ITX      = 1,
    RC_AVR4_ITX         = 2,
    RC_ANF0824          = 3,                            /** lorex **/
    RC_ANF0824C         = 4,                            /** samsung **/
    RC_LOREX_TYPE2      = 5,                            /** STM **/
	RC_IRC200			= 6,
    RC_ICA_ITX			= 7,
	RC_UNKNOWN          = 8,                /** unknown **/
    RC_ITX_NR
} RC_TYPE_NR;

typedef struct _PANNEL_RC_TABLE_T
{
    char vendor_name[RC_TYPE_MAX_LEN];
    u_char key_val[RC_INDEX_MAX_NUM];
    u_short remocon_id;
} __attribute__ ((packed)) PANNEL_RC_TABLE;

PANNEL_RC_TABLE _rc_table[RC_ITX_NR] =
{
    {
        NF_RC_AVR4816_ITX, 
        /** 0x0                 1                   2                   3                   4                   5  **/
        {   RC_BUTTON_POWER,    RC_BUTTON_ARCHIVE,  RC_BUTTON_ID,       RC_BUTTON_RETURN,   RC_BUTTON_SETUP,    RC_BUTTON_KEYLOCK,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_ENTER,    RC_BUTTON_SEQ,      RC_BUTTON_ZOOM,     RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_10,       RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            /**             0x10                                                                                     **/
            RC_BUTTON_FR,       RC_BUTTON_FF,       RC_BUTTON_UP,       RC_BUTTON_DOWN,     RC_BUTTON_LEFT,     RC_BUTTON_PAUSE, 
            RC_BUTTON_RIGHT,    RC_BUTTON_UNKNOWN,  RC_BUTTON_DISP,     RC_BUTTON_SEARCH,   RC_BUTTON_PTZ,      RC_BUTTON_PANIC, 
            RC_BUTTON_1,        RC_BUTTON_2,        RC_BUTTON_3,        RC_BUTTON_UNKNOWN,
            /**             0x20            **/ 
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN, 
            /**             0x30            **/
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN, 
            /**             0x40            **/
            RC_BUTTON_4,        RC_BUTTON_5,        RC_BUTTON_6,        RC_BUTTON_UNKNOWN,  RC_BUTTON_7,        RC_BUTTON_8,
            RC_BUTTON_9,        RC_BUTTON_0,        RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            /**             0x50            **/
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN, 
            /**             0x60            **/
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN, 
            /**             0x70            **/
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN, 
        },
          REMOCONID_IDVR400T //0
    },
    /**             0x0                  1               2                 3             4                5  **/
    {
        NF_RC_SVR4816_ITX, 
        { RC_BUTTON_POWER, RC_BUTTON_ARCHIVE, RC_BUTTON_ID, RC_BUTTON_RETURN, RC_BUTTON_SETUP, RC_BUTTON_KEYLOCK,
              RC_BUTTON_AUDIO, RC_BUTTON_PAUSE, RC_BUTTON_SEQ, RC_BUTTON_ZOOM, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_10, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
    /**             0x10                                                                                     **/
              RC_BUTTON_FR, RC_BUTTON_FF, RC_BUTTON_UP, RC_BUTTON_DOWN, RC_BUTTON_LEFT, RC_BUTTON_ENTER, RC_BUTTON_RIGHT,
              RC_BUTTON_UNKNOWN, RC_BUTTON_DISP, RC_BUTTON_SEARCH, RC_BUTTON_PTZ, RC_BUTTON_PANIC, RC_BUTTON_1,
              RC_BUTTON_2, RC_BUTTON_3, RC_BUTTON_UNKNOWN,
    /**             0x20            **/ 
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, 
    /**             0x30            **/
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, 
    /**             0x40            **/
              RC_BUTTON_4, RC_BUTTON_5, RC_BUTTON_6, RC_BUTTON_UNKNOWN, RC_BUTTON_7, RC_BUTTON_8,
              RC_BUTTON_9, RC_BUTTON_0, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
    /**             0x50            **/
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, 
    /**             0x60            **/
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, 
    /**             0x70            **/
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN
          },
          REMOCONID_IDVR400T	//1
    },
    /**             0x0                  1               2                 3             4                5  **/
    {
        NF_RC_AVR4_ITX, 
        { RC_BUTTON_POWER, RC_BUTTON_ARCHIVE, RC_BUTTON_UNKNOWN, RC_BUTTON_RETURN, RC_BUTTON_SETUP, RC_BUTTON_KEYLOCK,
              RC_BUTTON_UNKNOWN, RC_BUTTON_ENTER, RC_BUTTON_SEQ, RC_BUTTON_ZOOM, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
    /**             0x10                                                                                     **/
              RC_BUTTON_FR, RC_BUTTON_FF, RC_BUTTON_UP, RC_BUTTON_DOWN, RC_BUTTON_LEFT, RC_BUTTON_PAUSE, RC_BUTTON_RIGHT,
              RC_BUTTON_UNKNOWN, RC_BUTTON_DISP, RC_BUTTON_SEARCH, RC_BUTTON_PTZ, RC_BUTTON_PANIC, RC_BUTTON_1,
              RC_BUTTON_2, RC_BUTTON_3, RC_BUTTON_UNKNOWN,
    /**             0x20            **/ 
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, 
    /**             0x30            **/
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, 
    /**             0x40            **/
              RC_BUTTON_4, RC_BUTTON_5, RC_BUTTON_6, RC_BUTTON_UNKNOWN, RC_BUTTON_7, RC_BUTTON_8,
              RC_BUTTON_9, RC_BUTTON_0, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
    /**             0x50            **/
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, 
    /**             0x60            **/
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, 
    /**             0x70            **/
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN
          },
          REMOCONID_IDVR400T	//2
    },
    /**             0x0                  1               2                 3             4                5  **/
    {
        NF_RC_ANF0824CL, 
        { RC_BUTTON_POWER, RC_BUTTON_UNKNOWN, RC_BUTTON_6, RC_BUTTON_KEYLOCK, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_4, RC_BUTTON_5, RC_BUTTON_ZOOM, RC_BUTTON_RETURN, RC_BUTTON_UNKNOWN, ANF0824_RC_COMPONENT,
              RC_BUTTON_FR, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
    /**             0x10                                                                                     **/
              RC_BUTTON_1, RC_BUTTON_ID, RC_BUTTON_UP, RC_BUTTON_DOWN, RC_BUTTON_LEFT, RC_BUTTON_ENTER,
              RC_BUTTON_RIGHT, RC_BUTTON_SETUP, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, ANF0824_RC_INFO,
              RC_BUTTON_7, RC_BUTTON_8, RC_BUTTON_9, RC_BUTTON_3,
    /**             0x20            **/
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
    /**             0x30            **/
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
    /**             0x40            **/
              RC_BUTTON_10, RC_BUTTON_0, ANF0824_RC_RESERVED1, RC_BUTTON_PTZ, ANF0824_RC_VOL_PLUS, ANF0824_RC_VOL_MINUS,
              ANF0824_RC_AUDIO, RC_BUTTON_UNKNOWN, RC_BUTTON_DISP, RC_BUTTON_SEARCH, RC_BUTTON_SEQ, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, ANF0824_RC_PIC_FR, RC_BUTTON_2, RC_BUTTON_UNKNOWN,
    /**             0x50            **/
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_ARCHIVE, ANF0824_RC_VGA, ANF0824_RC_MODE, ANF0824_RC_DVR, RC_BUTTON_PAUSE, RC_BUTTON_UNKNOWN,
              RC_BUTTON_FF, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
    /**             0x60            **/
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
    /**             0x70            **/
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN
        },
        REMOCONID_IDVRLOREX	//3
    },
    {
        NF_RC_ANF0824CS, 
        /** 0x0                  1                  2                   3                   4                   5  **/
        { 
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_KEYLOCK,  RC_BUTTON_1,        RC_BUTTON_2,
            RC_BUTTON_3,        RC_BUTTON_UNKNOWN,  RC_BUTTON_4,        RC_BUTTON_5,        RC_BUTTON_6,        RC_BUTTON_UNKNOWN,
            RC_BUTTON_7,        RC_BUTTON_8,        RC_BUTTON_9,        RC_BUTTON_UNKNOWN,
            /**             0x10                                                                                     **/
            RC_BUTTON_UNKNOWN,  RC_BUTTON_0,        RC_BUTTON_UNKNOWN,  RC_BUTTON_RIGHT,    RC_BUTTON_PANIC,    ANF0824C_RC_STOP,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_LEFT,     RC_BUTTON_FR,       RC_BUTTON_PAUSE,    RC_BUTTON_FF,       ANF0824C_RC_VIEW,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            /**             0x20            **/
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  ANF0824C_RC_W,      RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_ZOOM,     RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_ID,
            RC_BUTTON_UP, RC_BUTTON_DOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
            /**             0x30            **/
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  ANF0824C_RC_OPEN_CLOSE, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN, ANF0824C_RC_T, RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            /**             0x40            **/
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_ENTER, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            /**             0x50            **/
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  ANF0824C_RC_AUDIO, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            /**             0x60            **/
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
            RC_BUTTON_ARCHIVE,  RC_BUTTON_UNKNOWN,  RC_BUTTON_SETUP,    RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_RETURN,
            /**             0x70            **/
            ANF0824C_RC_SCROLL_UP, ANF0824C_RC_SCROLL_DOWN, ANF0824C_RC_P_FF, ANF0824C_RC_PN_PLAY, ANF0824C_RC_PB_PLAY, ANF0824C_RC_P_FR,
            RC_BUTTON_10, RC_BUTTON_POWER, RC_BUTTON_PTZ, RC_BUTTON_SEARCH, ANF0824C_RC_FREEZE, ANF0824C_RC_ALARM,
            RC_BUTTON_DISP, ANF0824C_RC_RECLOCK, ANF0824C_RC_PRESET, RC_BUTTON_UNKNOWN
        },
        REMOCONID_SAMSUNG	//4
    },
    {
        NF_RC_LOREX_TYPE2, 
        /** 0x0                 1                   2                   3                   4                   5
         *  0x6                 7                   8                   9                   a                   b
         *  0xc                 d                   e                   f  **/
        { 
            /** 0x00            **/
            RC_BUTTON_POWER,    RC_BUTTON_UNKNOWN,  RC_BUTTON_6,        RC_BUTTON_KEYLOCK,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            RC_BUTTON_4,        RC_BUTTON_5,        RC_BUTTON_ZOOM,     RC_BUTTON_FR,       RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            RC_BUTTON_PAUSE,    RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            /** 0x10            **/
            RC_BUTTON_1,        RC_BUTTON_ID,       RC_BUTTON_UP,       RC_BUTTON_DOWN,     RC_BUTTON_LEFT,     RC_BUTTON_ENTER,
            RC_BUTTON_RIGHT,    RC_BUTTON_SETUP,    RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_SETUP,
            RC_BUTTON_7,        RC_BUTTON_8,        RC_BUTTON_9,        RC_BUTTON_3,
            /** 0x20            **/
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            /** 0x30            **/
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            /** 0x40            **/
            RC_BUTTON_10,       RC_BUTTON_0,        RC_BUTTON_UNKNOWN,  RC_BUTTON_PTZ,      RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            RC_BUTTON_AUDIO,    RC_BUTTON_UNKNOWN,  RC_BUTTON_DISP,     RC_BUTTON_SEARCH,   RC_BUTTON_SEQ,      RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_PANIC,    RC_BUTTON_2,        RC_BUTTON_UNKNOWN,
            /** 0x50            **/
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            RC_BUTTON_ARCHIVE,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_FF,       RC_BUTTON_UNKNOWN,
            RC_BUTTON_RETURN,   RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            /** 0x60            **/
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            /** 0x70            **/
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN,  RC_BUTTON_UNKNOWN
        },
        REMOCONID_IDVRLOREX	//5
    },

	{
		NF_RC_IRC200,
		{ 
			RC_BUTTON_POWER, RC_BUTTON_LOGOUT, RC_BUTTON_PANIC, RC_BUTTON_SEARCH, RC_BUTTON_ARCHIVE, RC_BUTTON_SETUP,
            RC_BUTTON_ALARM, RC_BUTTON_1, RC_BUTTON_2, RC_BUTTON_3, RC_BUTTON_4, RC_BUTTON_5,
            RC_BUTTON_6, RC_BUTTON_7, RC_BUTTON_8, RC_BUTTON_9,
    /**           0x10                                                                                     **/
            RC_BUTTON_10, RC_BUTTON_0, RC_BUTTON_ID, RC_BUTTON_DISP, RC_BUTTON_SEQ, RC_BUTTON_LOG,
            RC_BUTTON_FREEZE, RC_BUTTON_KEYLOCK, RC_BUTTON_AUDIO, RC_BUTTON_SNAPSHOT, RC_BUTTON_FR, RC_BUTTON_FF,
            RC_BUTTON_RESERVE, RC_BUTTON_BJUMP, RC_BUTTON_REWIND, RC_BUTTON_PAUSE,
    /**           0x20            **/
            RC_BUTTON_FJUMP, RC_BUTTON_RETURN, RC_BUTTON_MENU, RC_BUTTON_UP, RC_BUTTON_LEFT, RC_BUTTON_ENTER,
            RC_BUTTON_RIGHT, RC_BUTTON_DOWN, RC_BUTTON_ZOOM_W, RC_BUTTON_ZOOM_T, RC_BUTTON_FOCUS_N, RC_BUTTON_FOCUS_F,
            RC_BUTTON_PRESET, RC_BUTTON_AF, RC_BUTTON_ZOOM, RC_BUTTON_PTZ,
    /**           0x30            **/
            RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
    /**           0x40            **/
            RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
    /**           0x50            **/
            RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
    /**           0x60            **/
            RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
    /**           0x70            **/
            RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
            RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN
        },
        REMOCONID_IRC200 //6
    },
	/**             0x0                  1               2                 3             4                5  **/
	{NF_RC_ICA_ITX, { RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
			  RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
			  RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
	/**             0x10                                                                                     **/
			  RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
			  RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
			  RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
	/**             0x20            **/
			  RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
			  RC_BUTTON_UNKNOWN, RC_BUTTON_10, RC_BUTTON_UNKNOWN, RC_BUTTON_BJUMP, RC_BUTTON_UNKNOWN, RC_BUTTON_SETUP,
			  RC_BUTTON_RETURN, RC_BUTTON_FF, RC_BUTTON_POWER, RC_BUTTON_UNKNOWN,
	/**             0x30            **/
			  RC_BUTTON_SEQ, RC_BUTTON_FJUMP, RC_BUTTON_PANIC, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
			  RC_BUTTON_FR, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_DISP,
			  RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
	/**             0x40            **/
			  RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_REWIND, RC_BUTTON_UNKNOWN, RC_BUTTON_PAUSE, RC_BUTTON_UNKNOWN,
			  RC_BUTTON_9, RC_BUTTON_8, RC_BUTTON_7, RC_BUTTON_6, RC_BUTTON_5, RC_BUTTON_4,
			  RC_BUTTON_3, RC_BUTTON_2, RC_BUTTON_1, RC_BUTTON_0,
	/**             0x50            **/
			  RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
			  RC_BUTTON_UNKNOWN, RC_BUTTON_DOWN, RC_BUTTON_RIGHT, RC_BUTTON_UP, RC_BUTTON_LEFT, RC_BUTTON_UNKNOWN,
			  RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
	/**             0x60            **/
			  RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_MENU, RC_BUTTON_UNKNOWN,
			  RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
			  RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_ARCHIVE, RC_BUTTON_UNKNOWN,
	/**             0x70            **/
			  RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_ENTER, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
			  RC_BUTTON_SEARCH, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
			  RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN

		},
		REMOCONID_ICA_ITX // 9
	},
    {
        NF_RC_UNKNOWN, 
        { RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
    /**             0x10                                                                                     **/
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
    /**             0x20            **/
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
    /**             0x30            **/
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
    /**             0x40            **/
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
    /**             0x50            **/
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_ARCHIVE, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_FF, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
    /**             0x60            **/
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
    /**             0x70            **/
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN,
              RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN, RC_BUTTON_UNKNOWN
        },
        REMOCONID_UNKNOWN	//7
    }
};


static int debug = 0;
module_param(debug, int, 0);
MODULE_PARM_DESC(debug, "Debug level (0-2)");


/* define macro */
#define WRITE_REG(Addr, Value) ((*(volatile unsigned int *)(Addr)) = (Value))
#define READ_REG(Addr)         (*(volatile unsigned int *)(Addr))

/* debug */
static void repkey_timeout_handler(unsigned long data);
static DEFINE_TIMER(repkey_timeout_timer, repkey_timeout_handler, 0, 0);

#if REPEAT_USE_TIMER
static void repkey_repeat_handler(unsigned long data);
static DEFINE_TIMER(repkey_release_timer, repkey_repeat_handler, 0, 0);
#endif

static void repkey_timeout_handler(unsigned long data)
{
    del_timer(&repkey_timeout_timer);
}

//================================================================================================

#define MODULE_NAME 		"REMOCON"
#define MODULE_VENDOR		"ITX security"
#define DOT					"."

#define MODULE_MAJOR		"1"
#define MODULE_MINOR		"0"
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

#define	dprintk(num, format, args...) \
    do { \
        if (debug >= num) \
        printk(format, ##args); \
    } while (0)

#define	MAX_QUEUE_CNT				128
#define	DEFAULT_QUEUE_LEN		        50	

static unsigned long ReadQ[MAX_QUEUE_CNT];
static unsigned long ReadQCount = 0;
static unsigned int  ReadQLen  = DEFAULT_QUEUE_LEN;
static unsigned long ReadQHead = 0;
static unsigned long ReadQTail = 0;

#define Q_HEAD ReadQ[ReadQHead]
#define Q_TAIL ReadQ[ReadQTail]
#define Q_LAST ReadQ[(ReadQHead == 0) ? (ReadQLen - 1) : (ReadQHead -1)]
#define INC_Q(x,len) ((++(x))%(len))

static u64 last_input_time = 0;

static struct timer_list rc_timer;

#if USE_WORK_QUEUE
static struct work_struct rc_bh;
#endif
DECLARE_WAIT_QUEUE_HEAD(RcWaitQueue_Read);

static int rc_enable_flag = 0;
static int  rc_type=0;
static u16 remote_control_id;

static int get_rc_type(void);
static int samsung_remocon_read_key(u32 *data, int *is_pressed);

extern char *get_proc_cmd_line(void);
extern char *saved_command_line;
static u32 remocon_lp_cnt = 0;
static int remocon_prev_key = 0;

static int remocon_rpt_flag = 0;
static int remocon_buzzer_on_off_flag = 1;		//default is 0 , beep On is 1
static unsigned int _remocon_input_count = 0;   /** add by pakkhman 091021 **/
#if defined(ADJUST_REMOCON_TIMING)		// 100126 by pakkhman
	int _interval_mod=0;
#endif

static int  _model_type = 0;

static void rc_timer_func(unsigned long arg);
static void rc_register_kerneltimer(struct timer_list *pdata, unsigned long interval)
{
    init_timer(&rc_timer);
    rc_timer.expires    = get_jiffies_64() + interval;
    rc_timer.function   = rc_timer_func;
    add_timer(&rc_timer);
}


#if REPEAT_USE_TIMER
static void repkey_repeat_handler(unsigned long data)
{
    del_timer(&repkey_release_timer);

    dprintk(2, "release2\n");
    Q_HEAD = Q_LAST & 0xffff007f; // add release key to buffer
    ReadQHead = INC_Q(ReadQHead, ReadQLen);
    ReadQCount++;
    wake_up_interruptible(&RcWaitQueue_Read);

    remocon_rpt_flag = 0;
    remocon_prev_key = -1;

    return;
}
#endif

#if SOFT_REPEAT
#if REPEAT_USE_TIMER
#else
	static ulong rc_holding_time;
#endif
#endif

static int get_rc_type(void)
{
    char *s = NULL, *str_type = NULL;   
    int rc_idx = 0, i = 0, len = 0;

    s = (char*)saved_command_line;
    str_type = strstr(s, RC_TYPE_PROC_CMD);
   
#if 0	
    if(str_type == NULL)
    {
		if ((_model_type == MODEL_UTM5HGA_16) || (_model_type == MODEL_UTM5HGB_16)
		 || (_model_type == MODEL_UTM5HGA_08) || (_model_type == MODEL_UTM5HGB_08)) {
			rc_idx = RC_ICA_ITX;
		} else {
        	rc_idx = RC_IRC200; // default
		}
        printk("%s rc_type is null.. rc is default type %s\n", 
                __func__, _rc_table[rc_idx].vendor_name);
        remote_control_id = _rc_table[rc_idx].remocon_id;
    }
	else
	{
        char *tmp_str = str_type+strlen(RC_TYPE_PROC_CMD);
        int cnt = 0;

        while (1)
        {
            if (tmp_str[len] == ' ' || tmp_str[len] == '\n')
                break;
            else
                len++;

            cnt++;

            if (cnt == 11)
                break;
        }

        for (i = 0; i < NF_RC_NR;++i)
        {
            if (strnicmp(tmp_str, _rc_table[i].vendor_name, len) == 0)
            {
                rc_idx = i;
                break;
            }
        }

		printk("rc_idx : [%d]\n", rc_idx);
    }
    
    if (rc_idx == RC_ANF0824C)
        ;//samsung_rc_init();

    if (rc_idx >= RC_UNKNOWN || i == NF_RC_NR)
    {
		if ((_model_type == MODEL_UTM5HGA_16) || (_model_type == MODEL_UTM5HGB_16)
		 || (_model_type == MODEL_UTM5HGA_08) || (_model_type == MODEL_UTM5HGB_08)) {
        	rc_idx = RC_ICA_ITX;
		} else {
        	rc_idx = RC_IRC200;
		}
        printk("** WARNING ** Wrong Model [RC Type is Unknown] Set default %s Type\n",
                _rc_table[rc_idx].vendor_name);
    }
#else
	rc_idx=RC_ICA_ITX;
#endif

    remote_control_id = _rc_table[rc_idx].remocon_id;
	printk("remote_control_id : [%d]\n", remote_control_id);
	
#if defined(ADJUST_REMOCON_TIMING)		// 100126 by pakkhman
	_interval_mod = 2;		// default 2 by pakkhman
#endif

    printk("%s Remocon Type is %s\n", __FUNCTION__, _rc_table[rc_idx].vendor_name);

    return rc_idx;
}


static int samsung_remocon_read_key(u32 *data, int *is_pressed)
{
    volatile u32 codebyte, codebytex;
    volatile u16 remoconid;
    volatile u32 productid;

    u_char buff[32] = {0,};

#if 0
    *((u32 *)(&buff[4])) = READ_REG(IR_DATAH);
    *((u32 *)(&buff[0])) = READ_REG(IR_DATAL);

    dprintk(2, "buff=0x%08x 0x%08x\n", 
            *((u32*)buff), *((u32*)&buff[4]));
#endif

    //remoconid
    remoconid = ( buff[0] << 8 ) | buff[1];

    *((u32*)&buff[2]) <<= 3; // separator code + productid (5bit) padding 3bits

    productid = (buff[2] >> 4) & 0xf; // 1bit (separator code) + padded 3bit remove

    codebyte = buff[3];
    codebytex = buff[4]; // ~codebyte

    dprintk(1, "productid=%x ,", productid);
    dprintk(1, "remoconid=%x, %x ,", remoconid, remote_control_id);
    dprintk(1, "codebyte=%x, %x\n", codebyte, codebytex);

    if ( (codebyte | codebytex) == 0xff && (productid == 0x00) )
    {
#if SOFT_REPEAT
        /* determining repeat status */
        if( remocon_prev_key == codebyte ) { // repeat
            remocon_rpt_flag = 1;

            dprintk(2, "repeat timer reset \n");

#if REPEAT_USE_TIMER
            del_timer(&repkey_release_timer);
            repkey_release_timer.expires = get_jiffies_64() + (RELEASE_DURATION / HZ * 1000);
            add_timer(&repkey_release_timer);
#else
            rc_holding_time = 0;
#endif // REPEAT_USE_TIMER
            return 0;
            //return 1;
        } else {
            if( remocon_rpt_flag ) {
#if REPEAT_USE_TIMER
                del_timer(&repkey_release_timer);
#else
                rc_holding_time++;
#endif // REPEAT_USE_TIMER

                dprintk(2, "release2\n");
                Q_HEAD = Q_LAST & 0xffff007f; // add release key to buffer
                ReadQHead = INC_Q(ReadQHead, ReadQLen);
                ReadQCount++;

                wake_up_interruptible(&RcWaitQueue_Read);
            }
        }
        remocon_prev_key = codebyte;	// valid key is pressed
#endif // SOFT_REPEAT
            
        *data = ((remoconid<<16) | codebyte);
        *is_pressed = 1;
        remocon_rpt_flag = 0;

#if REPEAT_USE_TIMER
        del_timer(&repkey_release_timer);
        repkey_release_timer.expires = jiffies + msecs_to_jiffies(RELEASE_DURATION);
        add_timer(&repkey_release_timer);
#else
#endif
        
        return 1;	// valid key is pressed
    }

    return 0;
}

static int remocon_read_key(u32 *data, int *is_pressed)
{
    volatile u32 keylength=0, key1=0;
    volatile u32 codebyte, codebytex;
    volatile u16 remoconid;
    u_char buff[32] = {0,};

#if 0	
    if( !hiir_dev.repkey_checkflag ) {
//		printk("hiir_dev.repkey_checkflag:[%x]\n",hiir_dev.repkey_checkflag);	
        *data = remocon_prev_key;
        *is_pressed = 0;
        return 1;
    }

    *((u32 *)(&buff[4])) = READ_REG(IR_DATAH);
    *((u32 *)(&buff[0])) = READ_REG(IR_DATAL);
#endif

    codebyte = buff[2];
    codebytex = buff[3]; // ~codebyte

    //remoconid
    remoconid = ( buff[0] << 8 ) | buff[1];

    dprintk(2, "buff=0x%08x 0x%08x\n", 
            *((u32*)buff), *((u32*)&buff[4]));

    dprintk(1, "remoconid=%x, %x\n", remoconid, remote_control_id);
    dprintk(1, "codebyte=%x, %x\n", codebyte, codebytex);

    if ( (codebyte | codebytex) == 0xff && (remoconid == remote_control_id) )
    {
        remocon_rpt_flag = 1;
        remocon_prev_key = codebyte;	// valid key is pressed
        remocon_lp_cnt = 0;
        *data = remocon_prev_key;
        *is_pressed = 1;
        
		return 1;	// valid key is pressed
    }
    else if ( (keylength == 0x80000000) && (key1 == 0x80000000) )
    {
        if (remocon_lp_cnt > 0x0B)
            remocon_rpt_flag = 0;

        dprintk(3, "remocon 1 LoopCnt = 0x%08X", remocon_lp_cnt);
        remocon_lp_cnt = 0; // key is held down(auto repeato)
    }
    else
    {
        dprintk(3, "remocon 2 LoopCnt = 0x%08X", remocon_lp_cnt);
        remocon_prev_key = remocon_rpt_flag = remocon_lp_cnt = 0;
    }
	
    return 0;
}

static int irc200_remocon_read_key(u32 *data, int *is_pressed)
{
    volatile u32 key1 = 0;
	u8 device_id = 0;
	u8 buff[32] = {0,};
	volatile u8 codebyte = 0;
	volatile u16 remoconid = 0;
	
	unsigned int *irda=NULL;
	volatile unsigned int control=0, param0=0, param1=0, param2=0, status=0, irdata=0;

#if 0
    if (!hiir_dev.repkey_checkflag)
	{
        *data = remocon_prev_key;
        *is_pressed = 0;
        return 1;
    }
	
    *((u32 *)(&buff[4])) = READ_REG(IR_DATAH);
    *((u32 *)(&buff[0])) = READ_REG(IR_DATAL);
#else
	irda=(unsigned int *)base_irda;
	IRDA_WRITEL((irda + RC_PARAM2), 0x00111f77);
	control=IRDA_READ(irda);
	param0=IRDA_READ(irda + RC_PARAM0);
	param1=IRDA_READ(irda + RC_PARAM1);
	param2=IRDA_READ(irda + RC_PARAM2);
	status=IRDA_READ(irda + RC_STATUS);
	irdata=IRDA_READ(irda + RC_DATA);
	printk("control[0x%08x] param0[0x%08x] param1[0x%08x] param2[0x%08x] status[0x%08x] irdata[0x%08x]\n", 
				control, param0, param1, param2, status, irdata);
	return 0;
#endif

    remoconid = ( buff[0] << 8 ) | buff[1];
    codebyte = buff[3];
	device_id = buff[2];

	if (remote_control_id == remoconid) 
	{	
		remocon_rpt_flag = 1;
		remocon_prev_key = codebyte;  
		remocon_lp_cnt = 0;
		*data = ((device_id<<16) | remocon_prev_key);
		*is_pressed = 1;
		return 1;
	}
	else if (key1 >> 31)
	{
		if (remocon_lp_cnt > 0x0B)
			remocon_rpt_flag = 0;

		dprintk(3, "remocon 1 LoopCnt = 0x%08X\n", remocon_lp_cnt);
		remocon_lp_cnt = 0;
	}
	else
	{
		dprintk(3, "remocon 2 LoopCnt = 0x%08X\n", remocon_lp_cnt);
		remocon_prev_key = remocon_rpt_flag = remocon_lp_cnt = 0;
	}

	return 0;
}

static void rc_timer_func(unsigned long arg)
{
#if USE_WORK_QUEUE
    schedule_work(&rc_bh);
#endif
    rc_register_kerneltimer(NULL, RC_POLLING_INTERVAL(1));
}

extern void remocon_buzzer_on_off(u64 key);

static int ica_remocon_read_key(u32 *data, int *is_pressed)
{
    volatile u32 keylength = 0, key1 = 0;
    volatile u32 codebyte = 0, codebytex = 0;
    volatile u16 remoconid = 0;
    u_char buff[32] = {0, };

#if 0	
    if (hiir_dev.repkey_checkflag == 0) {
        *data = remocon_prev_key;
        *is_pressed = 0;
        return 1;
    }

    *((u32 *)(&buff[4])) = READ_REG(IR_DATAH);
    *((u32 *)(&buff[0])) = READ_REG(IR_DATAL);
#endif

    codebyte = buff[2];
    codebytex = buff[3]; // ~codebyte

    //remoconid
    remoconid = (buff[0] << 8) | buff[1];

    dprintk(2, "buff=0x%08x 0x%08x\n", *((u32*)buff), *((u32*)&buff[4]));

    dprintk(1, "remoconid=%x, %x\n", remoconid, remote_control_id);
    dprintk(1, "codebyte=%x, %x\n", codebyte, codebytex);

    if ((codebyte | codebytex) == 0xff && (remoconid == remote_control_id) )
    {
        remocon_rpt_flag = 1;
        remocon_prev_key = codebytex & 0x7f;	// valid key is pressed
        *data = remocon_prev_key;
        *is_pressed = 1;
        
		return 1;	// valid key is pressed
    }
    else if ( (keylength == 0x80000000) && (key1 == 0x80000000) )
    {
        if (remocon_lp_cnt > 0x0B)
            remocon_rpt_flag = 0;

        dprintk(3, "remocon 1 LoopCnt = 0x%08X", remocon_lp_cnt);
        remocon_lp_cnt = 0; // key is held down(auto repeato)
    }
    else
    {
        dprintk(3, "remocon 2 LoopCnt = 0x%08X", remocon_lp_cnt);
        remocon_prev_key = remocon_rpt_flag = remocon_lp_cnt = 0;
    }

    return 0;
}

static void workq_rc_bh(struct work_struct *work)
{
    u8 key = 0x00;
    u32 val = 0x00;
    int event = 0;
    int is_pressed = 0;
#if defined(ADJUST_REMOCON_TIMING)
	static int rc_key_prev=0, rc_key_curr=0;
	#if 0
		static int evt_cnt=0, is_pressed_prev=0, is_pressed_curr=0;
	#else
		static int is_pressed_prev=0, is_pressed_curr=0;
	#endif
#endif

    if (rc_type == RC_ANF0824C) 
	{
        if (samsung_remocon_read_key(&val, &is_pressed)) 
		{
            key = (val & 0x000000ff);
            event++;
        }
    }
	else if (rc_type == RC_IRC200) 
	{
        if (irc200_remocon_read_key(&val, &is_pressed)) 
		{
            key = (val & 0x000000ff);
            event++;
		}			
	}
	else if (rc_type == RC_ICA_ITX) 
	{
        if (ica_remocon_read_key(&val, &is_pressed)) 
		{
            key = (val & 0x000000ff);
            event++;
		}			
	}
	else 
	{
        if (remocon_read_key(&val, &is_pressed)) 
		{
            key = (val & 0x000000ff);
            event++;
        }
    }

#if defined(ADJUST_REMOCON_TIMING)		// 100126 by pakkhman
	if (event)
	{
		rc_key_curr = val;
		is_pressed_curr = is_pressed;
		if (is_pressed_curr && is_pressed_prev)
		{
			if ((rc_key_curr == rc_key_prev))
			{
			#if 0
				evt_cnt++;
				if ((evt_cnt % _interval_mod) != 0)
					return ;
			#else
				return ;
#endif
			}
		}
		rc_key_prev = rc_key_curr;
		is_pressed_prev = is_pressed_curr;
	}
#endif

#if 0
    if (event && remocon_buzzer_on_off_flag && is_pressed)
        remocon_buzzer_on_off(key);
#endif

	if (event && (ReadQCount < MAX_QUEUE_CNT) && rc_enable_flag && is_pressed) 
	{
		static int counter = 0;
		++_remocon_input_count;

		if (key >= 0x80 ) 
			key &= 0x7f;

		Q_HEAD = _rc_table[rc_type].key_val[key] | (u8)(is_pressed << 7) | ( val & 0xffff0000);;

		dprintk(1, "rc(%02d) = %02X (%08lX) is_pressed = %d\n", counter++, key, Q_HEAD, is_pressed);

		ReadQHead = INC_Q(ReadQHead, ReadQLen);
		ReadQCount++;
		wake_up_interruptible(&RcWaitQueue_Read);

#if !SOFT_REPEAT && FORCE_RELEASE
        Q_HEAD = Q_LAST & 0xffff007f;

        dprintk(2, "release3 %ld %ld %lx %lx\n", ReadQHead, ReadQTail, Q_HEAD, Q_LAST);

        ReadQHead = INC_Q(ReadQHead, ReadQLen);
        ReadQCount++;
        wake_up_interruptible(&RcWaitQueue_Read);
#endif
    }
}

/*==================================================================*/


static atomic_t hiir_s_available = ATOMIC_INIT(1);

static int rc_open(struct inode *inode, struct file *filp)
{
#if 0
    if (!atomic_dec_and_test(&hiir_s_available))
    {
        atomic_inc(&hiir_s_available);
        printk(KERN_DEBUG HIIR_PFX "Error: device already open.\n");
        return -EBUSY;
    }

    del_timer(&repkey_timeout_timer);

    hiir_dev.dev_parm = static_dev_param[rc_type];
    hiir_dev.head = 0;
    hiir_dev.tail = 0;
    hiir_dev.buf_len = DEFAULT_BUF_LEN;
    hiir_dev.enable_repkey = 0;
    hiir_dev.repkey_checkflag = 0;
    hiir_dev.repkey_delaytime = RC_ANTI_FLOOD_TIME_ITX1;
    hiir_dev.enable_keyup = 1;
    
#endif

    return 0;
}

static int rc_release(struct inode *inode, struct file *filp)
{
#if 0
    if (atomic_inc_and_test(&hiir_s_available))
    {
        printk(KERN_DEBUG HIIR_PFX "Error: device failed to close.\n");
        return -EFAULT;
    }
#endif

    return 0;
}

static ssize_t rc_read(struct file *filp, char *buf, size_t count, loff_t *f_pos)
{
    int realmax, loop, retstate;

    if ((!ReadQCount) && (filp->f_flags & O_NONBLOCK))
        return -EAGAIN;

    retstate = wait_event_interruptible(RcWaitQueue_Read, ReadQCount);

    if (retstate) return retstate;

    realmax = 0;

    if (ReadQCount) 
	{
        if (ReadQCount <= count)
            realmax = ReadQCount;
        else
            realmax = count;

        for (loop = 0; loop < realmax; ++loop) 
		{
            put_user(Q_TAIL, (unsigned int *)buf + loop);
            ReadQTail = INC_Q(ReadQTail, ReadQLen);
            ReadQCount--;
        }
    }

    return realmax;
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
static int rc_ioctl(struct inode *inode, struct file *flip,
					   unsigned int cmd, unsigned long arg)
#else
static long rc_ioctl(struct file *flip,
					   unsigned int cmd, unsigned long arg)
#endif
{
    int ret;
    int err, size;

    dprintk(1, "rc_ioctl called cmd=%d\n", _IOC_NR(cmd));

    if (_IOC_TYPE(cmd) != RC_IOCTL_MAGIC)	return -EINVAL;
    if (_IOC_NR(cmd) >= RC_IOCTL_MAXNR)		return -EINVAL;

    size = _IOC_SIZE(cmd);

    if (size) 
	{
        err = 0;
        if (_IOC_DIR(cmd) & _IOC_READ)
            err = access_ok(VERIFY_WRITE, (void *)arg, size);
        else if (_IOC_DIR(cmd) & _IOC_WRITE)
            err = access_ok(VERIFY_READ, (void *)arg, size);

        if (!err)
            return err;
    }

    switch (cmd) 
	{
        case RC_ONOFF:
            {
                int val;
                ret = copy_from_user((void *)&val, (void *)arg, size);
                if (val)
                    ReadQCount = 0;
                rc_enable_flag = val;
            }
            break;
        case RC_CHG_ID:
            {
                u32 val;
                ret = copy_from_user((void *)&val,(void *)arg, size);
                remote_control_id = (u16)val;
            }
            break;
        case RC_BUZZER_ON:
            {
                remocon_buzzer_on_off_flag = 1;
            }
            break;
        case RC_BUZZER_OFF:
            {
                remocon_buzzer_on_off_flag = 0;
            }
            break;
        case RC_INPUT_COUNT:                /** add by pakkhman 091021 **/
            {
                ret = copy_to_user((void *)arg, (const void *)&_remocon_input_count, (unsigned long)size);
            }
            break;
        default:
            dprintk(1, "Invalid cmd\n");
            return -EINVAL;
    }
    return 0;
}

static unsigned int rc_poll(struct file *file, poll_table *wait)
{
    unsigned int mask = 0;

    poll_wait(file, &RcWaitQueue_Read, wait);

    if (ReadQCount)
        mask |= POLLIN | POLLRDNORM;

    return mask;
}

static struct file_operations rc_fops = {
	.owner			=	THIS_MODULE,
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 35)
	.ioctl			=	rc_ioctl,
#else
	.unlocked_ioctl =	rc_ioctl,
#endif
	.open			=	rc_open,
	.read			=	rc_read,
	.poll			=	rc_poll,
	.release		=	rc_release,
};

static int __init rc_init(void)
{
	struct device *class_dev;
	unsigned int *irda=NULL;
	int ret=-1, gpio_bank=0, gpio_pin=0;
	u_int tmp=0;

	dprintk(0, "[RC Driver Load]\n");
	dprintk(0, "%s\n", version.rcsversion );
	dprintk(0, "%s\n", version.rcstime);

	if(alloc_chrdev_region(&_dev_number, 0, 1, DEV_NAME_RC) < 0)
	{
		dprintk(0, "Can't register device\n");
		goto rc_drv_load_fail;
	}

	_class_rc = class_create(THIS_MODULE, DEV_NAME_RC);

	cdev_init(&_cdev_rc, &rc_fops);
	_cdev_rc.owner = THIS_MODULE;
	
	if (cdev_add(&_cdev_rc, _dev_number, 1)) {
		dprintk(0, "[RC cdev add fail!]\n");
		goto rc_drv_load_fail;
	}

	class_dev = device_create(_class_rc, NULL, _dev_number, NULL, DEV_NAME_RC);
	if(IS_ERR(class_dev))
	{
		cdev_del(&_cdev_rc);
		dprintk(0, "[RC class_dev fail!]\n");
		goto rc_drv_load_fail;
	}
	else
		dprintk(1, "RC Device allocation Complete.\n");

	gpio_bank=GPIO_BANK1; gpio_pin=GPIO_PIN_20;
	tmp=((32 * gpio_bank) + gpio_pin);
	gpio_bank=tmp;
	if((ret=gpio_direction_input(gpio_bank)) != 0) {
		printk("[IRDA Receiver] Gpio Dir Input Fail");
		goto rc_drv_load_fail;
	}

	base_irda=(void*)ioremap(RC_BASE_ADDR, 0x20);
	if(NULL == base_irda) {
		printk("[IRDA ioremap fail!]\n");
		goto rc_drv_load_fail;
	}
	else {
		printk("base_irda [0x%08x]\n", (unsigned int)base_irda);
		irda=(unsigned int *)base_irda;
		#if 0
			IRDA_WRITEL((irda + RC_PARAM0), 0x04000032);
		#else
			IRDA_WRITEL((irda + RC_PARAM0), 0x04000030);
		#endif
		IRDA_WRITEL((irda + RC_PARAM1), 0x00700190);
		#if 0
			IRDA_WRITEL((irda + RC_PARAM2), 0x00001F77);
			IRDA_WRITEL((irda + RC_STATUS), 0x00000003);
			IRDA_WRITEL(irda, 0x00000001);
		#else
			IRDA_WRITEL((irda + RC_PARAM2), 0x00111F77);
			IRDA_WRITEL(irda, 0x00000005);
		#endif
	}

	#if 0
		_model_type = itx_check_model();
	#endif

	#if USE_WORK_QUEUE
		INIT_WORK(&rc_bh, workq_rc_bh); 
	#endif
	#if 0
		rc_type = get_rc_type();
	#else
		rc_type=RC_IRC200;
	#endif

#if 1
	rc_register_kerneltimer(NULL, RC_POLLING_INTERVAL(1));
#endif

	printk("[%s] rc_type = 0x%x _model_type = 0x%x\n", __FUNCTION__, rc_type, _model_type);

    printk("[RC Driver Load OK]\n");

	// insmod /lib/./modules/4.9.44+/hdal/irda/irda.ko
	return 0;

rc_drv_load_fail:
    return -1;
}

static void __exit rc_exit(void)
{
	iounmap(base_irda);
    del_timer(&rc_timer);
    del_timer(&repkey_timeout_timer);
#if REPEAT_USE_TIMER
    del_timer(&repkey_release_timer);
#endif

    flush_scheduled_work();

	nf_device_dealloc();

    printk("%s driver rmmod OK\n", __FUNCTION__);
}

module_init(rc_init);
module_exit(rc_exit);

MODULE_DESCRIPTION("Remote Control Driver");
MODULE_AUTHOR("chcha");
MODULE_LICENSE("Dual BSD/GPL");

