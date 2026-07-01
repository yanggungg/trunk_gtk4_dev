#!/bin/bash
#boot_ver=v1.10
#chipver=`head -1 /proc/pmu/chipver`
#chipid=`echo $chipver | cut -c 1-4`
echo -----------------------------------------------------------
echo "        Boot NVR_DUAL_32CH"
echo -----------------------------------------------------------
echo "/sbin/mdev" > /proc/sys/kernel/hotplug

echo "[vg_boot] NVR"
MODULE_PATH="/lib/modules/4.19.148"
#MODULE_PATH="/lib/modules/5.10.168"
MODEL_PATH=$(dirname $MODEL)
MODEL_NAME="${MODEL_PATH##*/}"
AD_MODULE="techpoint"
echo This model is $MODEL_NAME

insmod $MODULE_PATH/vos/kwrap/kwrap.ko
insmod $MODULE_PATH/hdal/comm/hwcopy/kdrv_hwcopy.ko
insmod $MODULE_PATH/hdal/comm/nvt_dmasys/nvt_dmasys.ko
insmod $MODULE_PATH/hdal/comm/drv_sys/nvt_drv_sys.ko
insmod $MODULE_PATH/hdal/comm/util/log.ko log_ksize=4096 crash_notify=/mnt/mtd/crash.sh	#crash to execute /mnt/mtd/crash.sh
echo /tmp > /proc/videograph/dumplog		#change log path to /tmp

insmod $MODULE_PATH/hdal/kdrv_cc_event/kdrv_cc_event.ko
insmod $MODULE_PATH/hdal/kflow_common/ms/ms.ko max_channels=16
insmod $MODULE_PATH/hdal/kflow_common/em/em.ko max_channels=16

insmod $MODULE_PATH/hdal/kdrv_videoout/lcd_codec/lcd_codec.ko
insmod $MODULE_PATH/hdal/kdrv_videoout/tve100/nvt_tve100.ko
insmod $MODULE_PATH/hdal/kdrv_videoout/hdmi/nvt_hdmi20.ko
insmod $MODULE_PATH/hdal/kdrv_videoout/lcd310/flcd300-common.ko
insmod $MODULE_PATH/hdal/kdrv_videoout/lcd310/flcd300-pip.ko gui_ddr=0 suspend_state=1 
insmod $MODULE_PATH/hdal/kdrv_videoout/lcd310/lcd310_1/flcd300-pip1.ko gui_ddr=0 suspend_state=1
insmod $MODULE_PATH/hdal/kdrv_videoout/lcd210/flcd200-common.ko
insmod $MODULE_PATH/hdal/kdrv_videoout/lcd210/flcd200-pip.ko gui_ddr=0 suspend_state=1

#insmod $MODULE_PATH/hdal/tp28xx/tp28xx_kdrv.ko dev_num=4 ibus=0,0,0,0 iaddr=0x88,0x8a,0x8c,0x8e vout_mode=5,5,5,5 vout_xcap=0x01020304,0x07080506,0x01020304,0x07080506 vout_vi=0x01020304,0x07080506,0x090a0b0c,0x0f100d0e vout_cdly=0x0000,0x0000,0x0000,0x0000 ch_map=0 clk_used=0x1 clk_driving=2 rstb_used=66,418

insmod $MODULE_PATH/hdal/kflow_videocapture/vcap316/vcap316_common.ko
insmod $MODULE_PATH/hdal/kflow_videocapture/vcap316/vcap316_host0.ko sync_time_div=90 ts_sync_time=300

insmod $MODULE_PATH/hdal/kdrv_videoprocess/vpe/kdrv_vpe.ko	
insmod $MODULE_PATH/hdal/kflow_videoprocess/vpe/kflow_vpe.ko mod_init=1 max_chip_num=2 max_eng_num=2 max_minor_num=256 max_md_lv_num=16 max_total_cam_ch=256 sw_bal_mode=1

insmod $MODULE_PATH/hdal/kdrv_audioio/nvt_audio.ko
insmod $MODULE_PATH/hdal/kflow_audioio/kflow_audio.ko

insmod $MODULE_PATH/hdal/kdrv_videoprocess/dei/kdrv_dei.ko sw_bal_mode=1
insmod $MODULE_PATH/hdal/kflow_videoprocess/dei/kflow_dei.ko max_chip_num=2 max_eng_num=2 max_minor_num=256 max_total_cam_ch=256

insmod $MODULE_PATH/hdal/kdrv_videojpeg/kdrv_jpg.ko jpeg_enc_max_chn=53 jpeg_dec_max_chn=32 jpeg_support_ep_bs=1
insmod $MODULE_PATH/hdal/kdrv_videojpeg/decoder_lib/kdrv_jpgdec.ko
insmod $MODULE_PATH/hdal/kdrv_videoenc/kdrv_venc.ko h26x_enc_max_width=3840 h26x_enc_max_height=2176 max_total_cam_ch=64
insmod $MODULE_PATH/hdal/nvt_vencrc/nvt_vencrc.ko
insmod $MODULE_PATH/hdal/kflow_videoenc/kflow_videoenc.ko
insmod $MODULE_PATH/hdal/kdrv_videodec/h26xdec.ko h26xd_max_width=4096 h26xd_max_height=4096 max_total_cam_ch=64
insmod $MODULE_PATH/hdal/kflow_videodec/kflow_videodec.ko

insmod $MODULE_PATH/hdal/kdrv_videoosg/kdrv_osg.ko
insmod $MODULE_PATH/hdal/kflow_videoosg/kflow_osg.ko max_chip_num=2
insmod $MODULE_PATH/hdal/kdrv_gfx2d/ssca/kdrv_ssca.ko
insmod $MODULE_PATH/hdal/kdrv_gfx2d/age/kdrv_age.ko
insmod $MODULE_PATH/hdal/kflow_gfx/kflow_gfx.ko

insmod $MODULE_PATH/hdal/kdrv_ai/kdrv_ai.ko
insmod $MODULE_PATH/hdal/kflow_ai/kflow_ai.ko

insmod $MODULE_PATH/hdal/kflow_common/gs/gs.ko max_channels=16 preset_frame_width=0 preset_frame_height=0
insmod $MODULE_PATH/hdal/kflow_common/usr/usr_proc.ko
insmod $MODULE_PATH/hdal/kflow_common/vpd/vpd.ko quiet=0 max_channels=16
insmod $MODULE_PATH/hdal/comm/ddr_arb/ddr_arb.ko
echo doing mdev-s
mdev -s
echo done!!
