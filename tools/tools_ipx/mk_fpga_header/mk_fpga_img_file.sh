CURDIR=($pwd)

echo "$CURDIR"

if [ -z $1 ]
then
	echo "argument[1] is NULL"
	exit
fi

if [ -z $2 ]
then
	echo "argument[1] is NULL"
	exit
fi

./mkimage -A arm -T firmware -C none -a 0x84000000 -n $2 -d $1.bin $1.img 
chmod 755 $1.img

######################################
####	ex)
#		argv[1] ===> fpga filename except for .bin
#		argv[2] ===> fpga_~~~~~
#		sh mk_fpga_img.sh argv[1] argv[2] 
#


