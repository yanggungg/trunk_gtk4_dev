# $1 : ./image/200_dvr_logo_bg_1080.uyvy
## $2 : ./image/200_dvr_logo_bg_1080.uyvy

mkimage -A arm -T firmware -C none -a 0x40400000 -e 0x40400000 -n "LOGO" \
				-d $1 $1.img

