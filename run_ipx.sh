#! /bin/sh

rm /tmp/x_set_start

# ZRAM
if [ $MODEL_TYPE = "_UTM7G_0412D" ]
then
echo "62914560" > /sys/block/zram0/disksize
echo "67108864" > /sys/block/zram0/disksize		#64M
mkswap /dev/zram0
swapon /dev/zram0
cat /proc/swaps
fi

MODEL_TYPE=`awk '/TARGET_MODEL/{ print substr($0, length("TARGET_MODEL=")+1) }' ./make.env.model`

CMDLINE=`cat /proc/cmdline`
TEMP_CMD=${CMDLINE#*num_ch=}
ITX_CH_NUM=${TEMP_CMD%% *}

##112MB - 4KB
echo "*********** CH NUM:$ITX_CH_NUM *************"
# CMEM_START=0x05600000
# CMEM_END=0x13600000
CMEM_START=0x05600000
CMEM_END=0x21600000

TEMP_CMD=${CMDLINE#*output_mode=}
ITX_OUTPUT_MODE=${TEMP_CMD%% *}

TEMP_CMD=${CMDLINE#*dual_type=}
ITX_DUAL_TYPE=${TEMP_CMD%% *}

echo "output mode :$ITX_OUTPUT_MODE"
echo "dual type :$ITX_DUAL_TYPE"

is_nfs=$(cat /proc/cmdline | grep "/dev/nfs" | wc -l)

if [ $is_nfs -gt 0 ]
then
	echo "ldconfig"
	ldconfig
fi

echo "vmstat"
vmstat 1 &

echo "## SYSCTL ##"
/sbin/sysctl -w vm.min_free_kbytes=8192
/sbin/sysctl -w vm.dirty_expire_centisecs=100
/sbin/sysctl -w vm.dirty_writeback_centisecs=100

/sbin/sysctl -w net.ipv4.tcp_synack_retries=2
/sbin/sysctl -w net.ipv4.tcp_syn_retries=2

/sbin/sysctl -w net.ipv4.tcp_tw_reuse=1
/sbin/sysctl -w net.ipv4.tcp_tw_recycle=1

/sbin/sysctl -w net.core.rmem_max=2097152
/sbin/sysctl -w net.core.wmem_max=2097152
/sbin/sysctl -w net.core.rmem_default=108544
/sbin/sysctl -w net.core.wmem_default=108544
/sbin/sysctl -w net.ipv4.tcp_rmem='4096 87380 2097152'
/sbin/sysctl -w net.ipv4.tcp_wmem='4096 65536 2097152'
/sbin/sysctl -w net.ipv4.tcp_mem='2097152 2097152 2097152'

/sbin/sysctl -w net.ipv4.tcp_keepalive_intvl=15
/sbin/sysctl -w net.ipv4.tcp_keepalive_probes=3
/sbin/sysctl -w net.ipv4.tcp_keepalive_time=300
/sbin/sysctl -w net.ipv4.tcp_fin_timeout=15
/sbin/sysctl -w net.ipv4.tcp_retries1=3
/sbin/sysctl -w net.ipv4.tcp_retries2=7
/sbin/sysctl -w net.ipv4.tcp_max_syn_backlog=128

# ios mobile reconnect issue
/sbin/sysctl -w net.ipv4.tcp_timestamps=0

#echo "nfedma_load.sh"
#/NFDVR/driver/nfedma_load.sh $CMEM_START $CMEM_END

echo "SST Start"
/NFDVR/driver/sst_load.sh $CMEM_START $CMEM_END

echo "novatek sys init"
cd /NFDVR/lib/gobj/IPXP5/sys_init/
./vg_boot.sh

#echo "DRIVER Load"
/NFDVR/driver/load_driver.sh $MODEL_TYPE

#echo "novatek module init"
#cd /NFDVR/lib/gobj/ANF8G/sys_init/
#./module_init.sh
#cd -

#QC
#/NFDVR/data/ipx_qc/ballboy

echo "X-SERVER Start"
export DISPLAY=:0.0
if [ $ITX_DUAL_TYPE = "2" ]
then
echo "Dual Display!"
if [ $ITX_OUTPUT_MODE = "hdmi" ]
then
echo "fb 1"
Xfbdev -ac -mouse mouse -fb /dev/fb1 -fp /usr/lib/X11/fonts/TTF -dpi 96 &
else
echo "fb 4"
Xfbdev -ac -mouse mouse -fb /dev/fb4 -fp /usr/lib/X11/fonts/TTF -dpi 96 &
fi
else
echo "tie Display!"
echo "fb 0"
Xfbdev -ac -mouse mouse -fb /dev/fb1 -fp /usr/lib/X11/fonts/TTF -dpi 96 &
fi

/NFDVR/wait_window &
## Make webra download bplayer.zip  
zip -rjv /tmp/bplayer.zip /NFDVR/data/bplayer

/NFDVR/pds/pds_run.sh &
/NFDVR/pds/pds_updater.sh &
/NFDVR/pds/rtsp_over_ws_run.sh &


# THIS SCRIPT TEMPORARY CODE WEBRA SERVER WORKING IN FIRMWARE MODE FOR UTM6GA 16CH
# START
cd /etc
FINDED=`cat ld.so.conf | grep "/NFDVR/webra/nginx/lib"`
if [ -z $FINDED ]; then
  echo "/NFDVR/webra/nginx/lib" >> ld.so.conf
  ldconfig
fi
# END

echo "NF-HOST Start"
cd /NFDVR
./nf_host &
