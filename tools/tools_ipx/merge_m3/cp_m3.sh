
if [ -d IPX0824 ]
then
	rm -rf IPX0824
fi

if [ -d IPX0824P ]
then
	rm -rf IPX0824P
fi

if [ -d IPX1648P ]
then
	rm -rf IPX1648P
fi

mkdir IPX0824
cp -a ../../../lib/nmf/lib_ipx0824/ipx_m3video_debug.xem3 ./IPX0824
cp -a ../../../lib/nmf/lib_ipx0824/ipx_dsp_debug.xe674 ./IPX0824
cp -a ../../../lib/nmf/lib_ipx0824/ipx_m3vpss_debug.xem3 ./IPX0824

mkdir -p IPX0824P
cp -a ../../../lib/nmf/lib_ipx0824p/ipx_dsp_debug.xe674 ./IPX0824P
cp -a ../../../lib/nmf/lib_ipx0824p/ipx_m3video.xem3 ./IPX0824P
cp -a ../../../lib/nmf/lib_ipx0824p/ipx_m3vpss_debug.xem3 ./IPX0824P

mkdir -p IPX1648P
cp -a ../../../lib/nmf/lib_ipx1648p/ipx_dsp_debug.xe674 ./IPX1648P
cp -a ../../../lib/nmf/lib_ipx1648p/ipx_m3video_debug.xem3 ./IPX1648P
cp -a ../../../lib/nmf/lib_ipx1648p/ipx_m3vpss_debug.xem3 ./IPX1648P

ls -la IPX0824 IPX0824P IPX1648P
