rtc_name="/dev/rtc0"

if [ -e $rtc_name ]
then
	echo "TIME : Read From RTC Driver"
else
ret=$(cat /proc/cmdline | grep "/dev/nfs" | wc -l)

if [ $ret -gt 0 ]
then
	echo "time sync 192.168.100.10"
	rdate -s 192.168.100.10
	date
fi
fi

echo "mknod device"

mknod /dev/ifsdev c 240 1
mknod /dev/ifsmem c 241 1
mknod /dev/ifsevt c 242 1           
#mknod /dev/cmem c 252 1
mknod /dev/cmem c 243 1

echo "load cmemk.....start:"$1" end:" $2
insmod /NFDVR/driver/cmemk.ko phys_start=$1 phys_end=$2

echo "load ifsdrv...."
#dvr_type_hdsdi => to detect physical disk location
#prerec_max_bufsize=24 24MB
#insmod /NFDVR/driver/ifsdrv.ko dvr_type_hdsdi=2 prerec_max_bufsize=64
#insmod /NFDVR/driver/ifsdrv.ko dvr_type_hdsdi=2 prerec_max_bufsize=64 unc_recover_blocknt=1
insmod /NFDVR/driver/ifsdrv.ko dvr_type_hdsdi=3 prerec_max_bufsize=64 unc_recover_blocknt=1

echo 0 > /proc/sys/kernel/hung_task_timeout_secs

echo "done...."

cat /proc/devices

cd /NFDVR/
#./proxy_svr &
./proxy_monitor &

#cat /proc/cmem
#cat /proc/ifs



