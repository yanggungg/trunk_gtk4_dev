
make clean

print_build_info()
{
	echo "1) Host Build.. fw image write for ramdisk"
	echo "2) Host Build.. fw image write for factory"

	exit
}

if [ -z $1 ]
then
	print_build_info
else
	if [ $1 = 1 ]
	then
		cp -av Makefile.nand256.nvt Makefile
	elif [ $1 = 2 ]
	then
		cp -av Makefile.nand256.nvt.factory Makefile
	else
		print_build_info
	fi
fi

pushd .
cd libmtd
cp -av libmtd.o.back libmtd.o 
cp -av libmtd_legacy.o.back libmtd_legacy.o 

popd

make
