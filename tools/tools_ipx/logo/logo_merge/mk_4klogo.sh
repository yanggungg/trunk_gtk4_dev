# $1 : Out Put Filename
# $2 : logo bg
# $3 : progress bar bg
# $4 : progress 1
# $5 : progress 2
# $6 : progress 3 
# $7 : warning logo

./merge $1 $2 $3 $4 $5 $6 $7 $8
gzip $1

#./mkimage -A arm -T firmware -C none -a 0x40400000 -e 0x40400000 -n "logo_"`date +%Y%m%d``date +%H%M` -d logo_bg_32.bmp.gz itx_logo.img
#./mkimage -A arm -T firmware -C none -a 0x40400000 -e 0x40400000 -n "logo_"`date +%Y%m%d``date +%H%M` -d $1.gz $1.img
./mkimage -A arm -T firmware -C none -a 0x40400000 -e 0x40400000 -n "logo_"`date +%Y%m%d``date +%H%M` -d $1.gz $1.img
chmod 755 $1.img
rm $1.gz

#UTM_UI100
#sh mk_logo.sh logo_itx_ui100 LOGO_ITX_100/logo_bg_digital.jpg LOGO_ITX_100/booting_unsupported_800_600.jpg

#VITEK
#sh mk_logo.sh logo_vitek LOGO_VITEK/logo_bg.jpg LOGO_VITEK/booting_unsupported_800_600.jpg

#ASP
#sh mk_logo.sh logo_asp LOGO_ASP/logo_bg.jpg LOGO_ASP/booting_unsupported_800_600.jpg

#HONEYWELL
#sh mk_logo.sh logo_honeywell LOGO_HONEYWELL/logo_bg.jpg LOGO_HONEYWELL/booting_unsupported_800_600.jpg

#UTM_UI200



#CBC


#LOGICOM


#GPS


#VICON


#QVS


# ITX_UI200_DIGITAL


#960H ITX1


#960H ITX2


#KMW


#HYBRID UI200


#DSS




#IPX_UI100_PHASEII(Full HD)


#TEST
#sh mk_logo.sh logo_test LOGO_TEST/logo_bg.jpg LOGO_TEST/logo_bg_unsupport.jpg
