
if [ "$1" = "nvr_ui100" ]
then
	output_filename=logo_ui100
	folder=LOGO_IPX_UI100
	logo_bg=$folder/logo_bg_fv.bmp
	phaseII=false
elif [ "$1" = "nvr_ui200" ]
then
	output_filename=logo_ui200
	folder=LOGO_IPX_UI200
	logo_bg=$folder/logo_bg_fv.bmp
	phaseII=false
elif [ "$1" = "nvr_ui1400" ]
then
	output_filename=logo_ui1400
	folder=LOGO_IPX_UI1400
	logo_bg=$folder/logo_bg_fv.bmp
	phaseII=false
elif [ "$1" = "videcon" ]
then
	output_filename=logo_videcon
	folder=LOGO_VIDECON
	logo_bg=$folder/logo_bg_fv.bmp
	phaseII=false
elif [ "$1" = "cbc" ]
then
	output_filename=logo_cbc
	folder=LOGO_CBC
	logo_bg=$folder/logo_bg_fv.bmp
	phaseII=false
elif [ "$1" = "i3dvr" ]
then
	output_filename=logo_i3dvr
	folder=LOGO_I3DVR
	logo_bg=$folder/logo_bg_fv.bmp
	phaseII=false
elif [ "$1" = "dss" ]
then
	output_filename=logo_dss
	folder=LOGO_DSS
	logo_bg=$folder/logo_bg_fv.bmp
	phaseII=false
elif [ "$1" = "takex" ]
then
	output_filename=logo_takex
	folder=LOGO_TAKEX
	logo_bg=$folder/logo_bg_fv.bmp
	phaseII=false
elif [ "$1" = "kobi" ]
then
	output_filename=logo_kobi
	folder=LOGO_KOBI
	logo_bg=$folder/logo_bg_fv.bmp
	phaseII=false
elif [ "$1" = "orion" ]
then
	output_filename=logo_orion
	folder=LOGO_ORION
	logo_bg=$folder/logo_bg_fv.bmp
	phaseII=false
elif [ "$1" = "qvs" ]
then
	output_filename=logo_qvs
	folder=LOGO_QVS
	logo_bg=$folder/logo_bg_fv.bmp
	phaseII=false
elif [ "$1" = "qvs_rev" ]
then
	output_filename=logo_qvs_rev
	folder=LOGO_QVS_rev
	logo_bg=$folder/logo_bg_fv.bmp
	phaseII=false
elif [ "$1" = "gps" ]
then
	output_filename=logo_gps
	folder=LOGO_GPS
	logo_bg=$folder/logo_bg_fv.bmp
	phaseII=false
elif [ "$1" = "kmw" ]
then
	output_filename=logo_kmw
	folder=LOGO_KMW
	logo_bg=$folder/logo_bg_fv.bmp
	phaseII=false
elif [ "$1" = "logicom" ]
then
	output_filename=logo_logicom
	folder=LOGO_LOGICOM
	logo_bg=$folder/logo_bg_fv.bmp
	phaseII=false
elif [ "$1" = "asp" ]
then
	output_filename=logo_asp
	folder=LOGO_ASP
	logo_bg=$folder/logo_bg_fv.bmp
	phaseII=false
elif [ "$1" = "g4s" ]
then
	output_filename=logo_g4s
	folder=LOGO_G4S
	logo_bg=$folder/logo_bg_fv.bmp
	phaseII=false
elif [ "$1" = "sunstate" ]
then
	output_filename=logo_sunstate
	folder=LOGO_SUNSTATE
	logo_bg=$folder/logo_bg_fv.bmp
	phaseII=false
elif [ "$1" = "japan" ]
then
	output_filename=logo_japan
	folder=LOGO_JAPAN
	logo_bg=$folder/logo_bg_fv.bmp
	phaseII=false
elif [ "$1" = "s1" ]
then
	output_filename=logo_s1
	folder=LOGO_S1
	logo_bg=$folder/logo_bg_fv.bmp
	phaseII=false
elif [ "$1" = "vicon" ]
then
	output_filename=logo_vicon
	folder=LOGO_VICON
	logo_bg=$folder/logo_bg_fv.bmp
	phaseII=false
elif [ "$1" = "teletec" ]
then
	output_filename=logo_teletec
	folder=LOGO_TELETEC
	logo_bg=$folder/logo_bg_fv.bmp
	phaseII=false
elif [ "$1" = "ambush" ]
then
	output_filename=logo_ambush
	folder=LOGO_AMBUSH
	logo_bg=$folder/logo_bg_fv.bmp
	phaseII=false
else
	echo "Undefined Command!!!"
	exit
fi

if [ "$phaseII" = "true" ]
then
	logo_prg_bar=$folder/progress_bg.bmp
	logo_prg1=$folder/progress_01.bmp
	logo_prg2=$folder/progress_02.bmp
	logo_prg3=$folder/progress_03.bmp
	logo_prg4=$folder/progress_04.bmp
	logo_warning=$folder/logo_bg_unsupport.bmp
else
	logo_prg_bar=$folder/progress_bg.bmp
	logo_prg1=$folder/progress_01.bmp
	logo_prg2=$folder/progress_02.bmp
	logo_prg3=$folder/progress_03.bmp
	logo_prg4=$folder/progress_04.bmp
	logo_warning=$folder/logo_bg_unsupport_fv.bmp
fi

# $1 : Out Put Filename
# $2 : logo bg
# $3 : progress bar bg
# $4 : progress 1
# $5 : progress 2
# $6 : progress 3 
# $7 : warning logo

./merge $output_filename $logo_bg $logo_prg_bar $logo_prg1 $logo_prg2 $logo_prg3 $logo_prg4 $logo_warning
gzip $output_filename

#./mkimage -A arm -T firmware -C none -a 0x40400000 -e 0x40400000 -n "logo_"`date +%Y%m%d``date +%H%M` -d logo_bg_32.bmp.gz itx_logo.img
./mkimage -A arm -T firmware -C none -a 0x40400000 -e 0x40400000 -n "logo_"`date +%Y%m%d``date +%H%M` \
			-d $output_filename.gz $output_filename.img
chmod 755 $output_filename.img
rm $output_filename.gz
