#ifndef __NF_UTIL_DRV_H__
#define __NF_UTIL_DRV_H__

#define DEVNAME_DRV_EXT             "/dev/drv_ext"

int nf_u_drv_init(void);
void nf_u_drv_system_reset(void);
void nf_u_drv_cntl_buzzer(void);

#endif

