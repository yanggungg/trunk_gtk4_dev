./mkimage -A arm -T firmware -C none -a 0x40400000 -e 0x40400000 -n "logo_1920x1080" -d $1 1920x1080.img
./mkimage -A arm -T firmware -C none -a 0x40400000 -e 0x40400000 -n "logo_1280x720" -d $2 1280x720.img
./mkimage -A arm -T firmware -C none -a 0x40400000 -e 0x40400000 -n "logo_1280x1024" -d $3 1280x1024.img
./mkimage -A arm -T firmware -C none -a 0x40400000 -e 0x40400000 -n "logo_800x600" -d $4 800x600.img
./mkimage -A arm -T firmware -C none -a 0x40400000 -e 0x40400000 -n "logo_warning" -d $5 warning.img

sh mk_logo.sh $6 1920x1080.img 1280x720.img 1280x1024.img 800x600.img warning.img
rm 1920x1080.img
rm 1280x720.img
rm 1280x1024.img
rm 800x600.img
rm warning.img

### example ####
#sh mk_logoimg.sh ./LOGO_ITX_100/logo_bg_1920x1080.jpg ./LOGO_ITX_100/logo_bg_1280x720.jpg ./LOGO_ITX_100/logo_bg_1280x1024.jpg ./LOGO_ITX_100/logo_bg_800x600.jpg ./LOGO_ITX_100/booting_unsupported_800_600.jpg logo_itx_ui100
#sh mk_logoimg.sh ./LOGO_VITEK/logo_bg_1920x1080.jpg ./LOGO_VITEK/logo_bg_1280x720.jpg ./LOGO_VITEK/logo_bg_1280x1024.jpg ./LOGO_VITEK/logo_bg_800x600.jpg ./LOGO_VITEK/booting_unsupported_800_600.jpg logo_vitek
#sh mk_logoimg.sh ./LOGO_ASP/logo_bg_1920x1080.jpg ./LOGO_ASP/logo_bg_1280x720.jpg ./LOGO_ASP/logo_bg_1280x1024.jpg ./LOGO_ASP/logo_bg_800x600.jpg ./LOGO_ASP/booting_unsupported_800_600.jpg logo_asp
#sh mk_logoimg.sh ./LOGO_HONEYWELL/logo_bg_1920x1080.jpg ./LOGO_HONEYWELL/logo_bg_1280x720.jpg ./LOGO_HONEYWELL/logo_bg_1280x1024.jpg ./LOGO_HONEYWELL/logo_bg_800x600.jpg ./LOGO_HONEYWELL/booting_unsupported_800_600.jpg logo_honeywell
#sh mk_logoimg.sh ./LOGO_GPS/logo_bg_1920x1080.jpg ./LOGO_GPS/logo_bg_1280x720.jpg ./LOGO_GPS/logo_bg_1280x1024.jpg ./LOGO_GPS/logo_bg_800x600.jpg ./LOGO_GPS/booting_unsupported_800_600.jpg logo_gps
#sh mk_logoimg.sh ./LOGO_I3DVR/logo_bg_1920x1080.jpg ./LOGO_I3DVR/logo_bg_1280x720.jpg ./LOGO_I3DVR/logo_bg_1280x1024.jpg ./LOGO_I3DVR/logo_bg_800x600.jpg ./LOGO_I3DVR/booting_unsupported_800_600.jpg logo_i3dvr
#sh mk_logoimg.sh ./LOGO_VIDECON/logo_bg_1920x1080.jpg ./LOGO_VIDECON/logo_bg_1280x720.jpg ./LOGO_VIDECON/logo_bg_1280x1024.jpg ./LOGO_VIDECON/logo_bg_800x600.jpg ./LOGO_VIDECON/booting_unsupported_800_600.jpg logo_videcon
#sh mk_logoimg.sh ./LOGO_ORION/logo_bg_1920x1080.jpg ./LOGO_ORION/logo_bg_1280x720.jpg ./LOGO_ORION/logo_bg_1280x1024.jpg ./LOGO_ORION/logo_bg_800x600.jpg ./LOGO_ORION/booting_unsupported_800_600.jpg logo_orion
#sh mk_logoimg.sh ./LOGO_CBC/logo_bg_1920x1080.jpg ./LOGO_CBC/logo_bg_1280x720.jpg ./LOGO_CBC/logo_bg_1280x1024.jpg ./LOGO_CBC/logo_bg_800x600.jpg ./LOGO_CBC/booting_unsupported_800_600.jpg logo_cbc
#sh mk_logoimg.sh ./LOGO_ITX_1400/logo_bg_1920x1080.jpg ./LOGO_ITX_1400/logo_bg_1280x720.jpg ./LOGO_ITX_1400/logo_bg_1280x1024.jpg ./LOGO_ITX_1400/logo_bg_800x600.jpg ./LOGO_ITX_1400/booting_unsupported_800_600.jpg logo_itx_ui1400
#sh mk_logoimg.sh ./LOGO_KOBI/logo_bg_1920x1080.jpg ./LOGO_KOBI/logo_bg_1280x720.jpg ./LOGO_KOBI/logo_bg_1280x1024.jpg ./LOGO_KOBI/logo_bg_800x600.jpg ./LOGO_KOBI/booting_unsupported_800_600.jpg logo_kobi
#sh mk_logoimg.sh ./LOGO_TAKENAKA/logo_bg_1920x1080.jpg ./LOGO_TAKENAKA/logo_bg_1280x720.jpg ./LOGO_TAKENAKA/logo_bg_1280x1024.jpg ./LOGO_TAKENAKA/logo_bg_800x600.jpg ./LOGO_TAKENAKA/booting_unsupported_800_600.jpg logo_takenaka
#sh mk_logoimg.sh ./LOGO_CSI/logo_bg_1920x1080.jpg ./LOGO_CSI/logo_bg_1280x720.jpg ./LOGO_CSI/logo_bg_1280x1024.jpg ./LOGO_CSI/logo_bg_800x600.jpg ./LOGO_CSI/booting_unsupported_800_600.jpg logo_csi
#sh mk_logoimg.sh ./LOGO_QVS/logo_bg_1920x1080.jpg ./LOGO_QVS/logo_bg_1280x720.jpg ./LOGO_QVS/logo_bg_1280x1024.jpg ./LOGO_QVS/logo_bg_800x600.jpg ./LOGO_QVS/booting_unsupported_800_600.jpg logo_qvs
#sh mk_logoimg.sh ./LOGO_ASWAR/logo_bg_1920x1080.jpg ./LOGO_ASWAR/logo_bg_1280x720.jpg ./LOGO_ASWAR/logo_bg_1280x1024.jpg ./LOGO_ASWAR/logo_bg_800x600.jpg ./LOGO_ASWAR/booting_unsupported_800_600.jpg logo_aswar
