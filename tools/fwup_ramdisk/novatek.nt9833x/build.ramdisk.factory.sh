# for fw write using ramdisk
RAMDISK_FS_SVN=http://192.168.200.5/svn/dvr/anf8g/filesystem/release/trunk.ramdisk.factory
RAMDISK_FS=ramdisk_temp
RAMDISK_FW=ramdisk_fwwrite

print_build_info()
{
	echo "1) ANF8GN factory fw write for 256Nand"
	exit
}

if [ -z $1 ]
then
	print_build_info
else
	if [ -z $2 ]
	then
		if [ $1 = 1 ]
		then
			rm -rf $RAMDISK_FS $RAMDISK_FW ./mnt $RAMDISK_FW.tgz ramdisk_fwwrite.gz

			svn export $RAMDISK_FS_SVN $RAMDISK_FS

			pushd .
			cd $RAMDISK_FS
			cp -av ../lib_strip.sh ./
			sh lib_strip.sh
			rm lib_strip.sh
			popd

#			cp -av Makefile.nand256.nvt Makefile
#			make clean
#			make
			sh build.host.sh 2
			cp -av fwup_host $RAMDISK_FS/HOST/

#			dd if=/dev/zero of=ramdisk_fwwrite bs=1k count=30000
#			dd if=/dev/zero of=$RAMDISK_FW bs=1k count=30000
			# 10M -> kernel parameter ramdisk_size is 10240 (1024 * 1=1M * 10-10M)
			dd if=/dev/zero of=$RAMDISK_FW bs=1k count=30000 # 30M
#			mke2fs ramdisk_fwwrite
			mke2fs ./$RAMDISK_FW

			mkdir ./mnt
#			sudo mount -o loop ./ramdisk_fwwrite ./mnt/
			sudo mount -o loop ./$RAMDISK_FW ./mnt/

			cd ./$RAMDISK_FS
			chmod 755 etc/init.d/S99host
			sudo cp -r ./ ../mnt
			cd -

			sudo chmod 777 -R ./mnt
			sudo umount ./mnt

			gzip $RAMDISK_FW
		fi
	else
		if [ $2 = 1 ]
		then
			cp -avf $RAMDISK_FW.gz ~/filesys_anf5g/NFDVR/data/install/ramdisk_fwwrite_256M.gz
		elif [ $2 = 2 ]
		then
			cp -avf $RAMDISK_FW.gz ~/filesys_anf5g/NFDVR/data/install/ramdisk_fwwrite_128M.gz
		else
			print_build_info
		fi
	fi
fi
