
print_build_info()
{
	echo "1) UBIFS Filesystem for nand"
	echo "2) EXT4  Filesystem for emmc"

	exit
}

if [ -z $1 ]
then
	print_build_info
else
	if [ $1 = 1 ]
	then
		cp -av Makefile.ubifs Makefile
		make
	elif [ $1 = 2 ]
	then
		cp -av Makefile.ext4 Makefile
		make
	else
		print_build_info
	fi
fi

