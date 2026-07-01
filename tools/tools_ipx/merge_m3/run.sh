if [ "$1" = "ipx0824" ]
then
    echo "Make IPX0824 M3 Binary!!"
	sh merge_m3.sh ipx0824
	sh merge_m3.sh ipx_m3 IPX0824/ipx_m3vpss_debug.xem3 IPX0824/ipx_m3video_debug.xem3 IPX0824/ipx_dsp_debug.xe674
	mv ipx_m3.img ipx0824_m3.img
    exit
elif [ "$1" = "ipx0824p" ]
then
    echo "Make IPX0824P M3 Binary!!"
	sh merge_m3.sh ipx0824p
	sh merge_m3.sh ipx_m3 IPX0824P/ipx_m3vpss_debug.xem3 IPX0824P/ipx_m3video_debug.xem3 IPX0824P/ipx_dsp_debug.xe674
	mv ipx_m3.img ipx0824p_m3.img
    exit
elif [ "$1" = "ipx1648p" ]
then
    echo "Make IPX1648P M3 Binary!!"
	sh merge_m3.sh ipx1648p
	sh merge_m3.sh ipx_m3 IPX1648P/ipx_m3vpss_debug.xem3 IPX1648P/ipx_m3video_debug.xem3 IPX1648P/ipx_dsp_debug.xe674
	mv ipx_m3.img ipx1648p_m3.img
    exit
else
    echo "M3 Binary Not Cpoy!!"
fi

