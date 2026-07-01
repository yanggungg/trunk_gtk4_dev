#!/bin/sh
#
echo "## load nfedma driver start:"$1" end:" $2
insmod /NFDVR/driver/nfedma_drv.ko cmem_start_addr=$1 cmem_end_addr=$2

rm -f /dev/nfedma
mknod /dev/nfedma c `awk "\\$2==\"nfedma\" {print \\$1}" /proc/devices` 0
