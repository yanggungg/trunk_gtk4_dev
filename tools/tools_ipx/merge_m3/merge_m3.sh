# argv[1] : Output file
# argv[2] : Input vpss m3 file
# argv[3] : Input video m3 file
# argv[4] : Input dsp file
# ex
# sh merge_m3.sh ipx_m3 IPX0824/ipx_m3vpss_debug.xem3 IPX0824/ipx_m3video_debug.xem3 IPX0824/ipx_dsp_debug.xe674
# sh merge_m3.sh ipx_m3 IPX0824P/ipx_m3vpss_debug.xem3 IPX0824P/ipx_m3video_debug.xem3 IPX0824P/ipx_dsp_debug.xe674
# sh merge_m3.sh ipx_m3 IPX1648P/ipx_m3vpss_debug.xem3 IPX1648P/ipx_m3video_debug.xem3 IPX1648P/ipx_dsp_debug.xe674

if [ "$1" = "ipx0824" ]
then
	echo "8CH M3 Binary Cpoy!!"
	cp -av ../../../lib/nmf/lib_ipx0824/ipx_dsp_debug.xe674 ./IPX0824/ipx_dsp_debug.xe674
	cp -av ../../../lib/nmf/lib_ipx0824/ipx_m3vpss_debug.xem3 ./IPX0824/ipx_m3vpss_debug.xem3
	cp -av ../../../lib/nmf/lib_ipx0824/ipx_m3video_debug.xem3 ./IPX0824/ipx_m3video_debug.xem3
	exit
elif [ "$1" = "ipx0824p" ]
then
	echo "8CH Pro M3 Binary Cpoy!!"
	cp -av ../../../lib/nmf/lib_ipx0824p/ipx_dsp_debug.xe674 ./IPX0824P/ipx_dsp_debug.xe674
	cp -av ../../../lib/nmf/lib_ipx0824p/ipx_m3vpss_debug.xem3 ./IPX0824P/ipx_m3vpss_debug.xem3
	cp -av ../../../lib/nmf/lib_ipx0824p/ipx_m3video_debug.xem3 ./IPX0824P/ipx_m3video_debug.xem3
	exit
elif [ "$1" = "ipx1648p" ]
then
	echo "16CH Pro M3 Binary Cpoy!!"
	cp -av ../../../lib/nmf/lib_ipx1648p/ipx_dsp_debug.xe674 ./IPX1648P/ipx_dsp_debug.xe674
	cp -av ../../../lib/nmf/lib_ipx1648p/ipx_m3vpss_debug.xem3 ./IPX1648P/ipx_m3vpss_debug.xem3
	cp -av ../../../lib/nmf/lib_ipx1648p/ipx_m3video_debug.xem3 ./IPX1648P/ipx_m3video_debug.xem3
	exit
else
	echo "M3 Binary Not Cpoy!!"
fi

if [ -z $2 ]
then
	echo "Argument 2 is NULL"
	exit
fi

if [ -z $3 ]
then
	echo "Argument 3 is NULL"
	exit
fi
if [ -z $4 ]
then
	echo "Argument 4 is NULL"
	exit
fi

echo -e "\n\n$2 Converting.. Start"
./mkimage_org -A arm -T firmware -C none -a 0x90000000 -e 0x90000000 -n "m3Vpss_"`date +%Y%m%d``date +%H%M` -d $2 $2.img
echo -e "$2 Converting.. Finish!!.\n"

echo "$3 Converting.. Start"
./mkimage_org -A arm -T firmware -C none -a 0x92000000 -e 0x92000000 -n "m3Video_"`date +%Y%m%d``date +%H%M` -d $3 $3.img
echo -e "$3 Converting.. Finish!!.\n\n"

echo "$4 Converting.. Start"
./mkimage_org -A arm -T firmware -C none -a 0x94000000 -e 0x94000000 -n "dsp_"`date +%Y%m%d``date +%H%M` -d $4 $4.img
echo -e "$4 Converting.. Finish!!.\n\n"

echo "File Merge Start!!"
./merge_m3 $1 $2.img $3.img $4.img
echo -e "File Merge Finish!!\n\n"

gzip -9 $1

echo -e "\n\n$1 Converting.. Start"
./mkimage_org -A arm -T firmware -C none -a 0x84000000 -e 0x84000000 -n "m3_"`date +%Y%m%d``date +%H%M` -d $1.gz $1.img
echo -e "$1 Converting.. Finish!!."

chmod 755 $1.img
rm $1.gz $2.img $3.img $4.img


