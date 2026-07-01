./mkimage -A arm -T firmware -C none -a 0x40400000 -e 0x40400000 -n "logo_3840x2160" -d $1 3840x2160.img
./mkimage -A arm -T firmware -C none -a 0x40400000 -e 0x40400000 -n "logo_1920x1080" -d $2 1920x1080.img
./mkimage -A arm -T firmware -C none -a 0x40400000 -e 0x40400000 -n "logo_1280x720" -d $3 1280x720.img
./mkimage -A arm -T firmware -C none -a 0x40400000 -e 0x40400000 -n "logo_1280x1024" -d $4 1280x1024.img
./mkimage -A arm -T firmware -C none -a 0x40400000 -e 0x40400000 -n "logo_800x600" -d $5 800x600.img
./mkimage -A arm -T firmware -C none -a 0x40400000 -e 0x40400000 -n "logo_warning" -d $6 warning.img

sh mk_4klogo.sh $7 3840x2160.img 1920x1080.img 1280x720.img 1280x1024.img 800x600.img warning.img
rm 3840x2160.img
rm 1920x1080.img
rm 1280x720.img
rm 1280x1024.img
rm 800x600.img
rm warning.img
