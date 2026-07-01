#!/bin/bash

CURR_SERVER=$(echo $SSH_CONNECTION | cut -d ' ' -f3)

source ./fw_env_var.mk

function prompt_continue_question
{
	if [ $auto_work = "auto" ]; then
		return 0;
	fi

	echo "==================> Next : $1"
	while true
	do
		echo -e "Continue? [Y/N]? \c "
		read opt
		if [ "$opt" = "n" ]
		then
			echo "Firmware file make tool exit.... thank you.."
			exit
		elif [ "$opt" = "N" ]
		then
			echo "Firmware file make tool exit.... thank you.."
			exit
		elif [ "$opt" = "y" ]
		then
			break
		elif [ "$opt" = "Y" ]
		then
			break
		else
			if [ -n "$opt" ]
			then
				echo "Invalid character"
			else
				break
			fi
		fi
	done
}

function prompt_pass_question
{
	if [ $auto_work = "auto" ]; then
		return 0;
	fi

	local opt1
	while true
	do
		echo -e "Do you want to strip library? [ Strip ==>y, Not Strip ==> Enter or n ] \c "
		read opt

		if [ "$opt" = "y" ]
		then
			let "opt1=1"
			return $opt1
		elif [ "$opt" = "Y" ]
		then
			let "opt1=1"
			return $opt1
		elif [ "$opt" = "n" ]
		then
			let "opt1=2"
			return $opt1
		elif [ "$opt" = "N" ]
		then
			let "opt1=2"
			return $opt1
		else
			if [ -n "$opt" ]
			then
				echo "Invalid character"
			else
				let "opt1=2"
				return $opt1
			fi
		fi
	done
}

function cp_webra_file
{
        echo "========== Copying WEBRA files ==================="
#	rm $DIR_USER_FW_FILESYS/$DIR_WEB_LANG/*
        DIR_TARGET_WEBRA=$DIR_TARGET_FILESYS_USR/$DIR_WEB
	srcfiles=( $( cat $DIR_TARGET_WEBRA/srcfiles ) )

        FW_WEBRA_PATH=$DIR_USER_FW_FILESYS/$DIR_WEB

        if [ -e $FW_WEBRA_PATH ];
        then
          rm -rvf $FW_WEBRA_PATH;
  	  install -dv $FW_WEBRA_PATH
        fi

	for src in ${srcfiles[@]}
	do
          echo "PROCESS for $DIR_TARGET_WEBRA/$src"
          if [[ -n "`echo $src | grep "^-.*" 2> /dev/null`" ]];
          then
            rmfile=`expr "$src" : '-\(.*\)'`
            echo "$rmfile removing"
            rm -rfv $FW_WEBRA_PATH/$rmfile
          elif [[ -n "`echo $src | grep "^+.*" 2> /dev/null`" ]];
          then
            src=`expr "$src" : '+\(.*\)'`
            if [ -d $DIR_TARGET_WEBRA/$src ];
            then
              echo "$src is ISDIR: make DIR for $src"
              install -dv $FW_WEBRA_PATH/$src
            fi
          else
            if [ -d $DIR_TARGET_WEBRA/$src ];
            then
              echo "$src is ISDIR: make DIR for $src"
              install -dv $FW_WEBRA_PATH/$src
              cp -av $DIR_TARGET_WEBRA/$src/* $FW_WEBRA_PATH/$src/
            elif [ -L $DIR_TARGET_WEBRA/$src ];
            then
              echo "$src is SYMLINK: copy $orig"

              orig_file=$(readlink -f $DIR_TARGET_WEBRA/$src)

              rm -f $FW_WEBRA_PATH/$src
              cp -afvL $orig_file $FW_WEBRA_PATH/$src
            else
              cp -afv $DIR_TARGET_WEBRA/$src $FW_WEBRA_PATH/$src
            fi
          fi
	done

	cd $DIR_USER_FW_FILESYS/$DIR_WEB_SCRIPT
	find . -name .svn -print0 | xargs -0 rm -rf
	cd -
        echo "========== Copied WEBRA files ==================="
}

function cp_nmf_file
{

	echo "DIR_USER_NMF_PATH --> $DIR_USER_NMF_PATH"
	echo "DIR_USER_FW_NMF_PATH --> $DIR_USER_FW_NMF_PATH"
	rm -rf $DIR_USER_FW_NMF_PATH/*
	cp -a $DIR_USER_NMF_PATH/* $DIR_USER_FW_NMF_PATH/
}

function cp_bmp_file
{
	local bmp_4d1_dir

	rm -rf ./NFDVR/data/gui/bmp

	bmp_4d1_dir=$DIR_BMP_IPX_4D1

	echo $DIR_TARGET_FILESYS_NFDVR
	echo $bmp_4d1_dir

	if [ -d $DIR_TARGET_FILESYS_NFDVR/$bmp_4d1_dir ]
	then
		# Added By pakkhman
		pushd .
		cd NFDVR

		mkdir -p $bmp_4d1_dir

		echo $DIR_TARGET_FILESYS_NFDVR/$bmp_4d1_dir
		echo `pwd`

		cp -a $DIR_TARGET_FILESYS_NFDVR/$bmp_4d1_dir/* $bmp_4d1_dir
		
		# Added By pakkhman
		popd
	fi
}

function print_help_msg
{
	echo "============================================"
	echo "command) sh nf_fw_upgrade.sh [data] [word] [time]"
	echo "ex)      sh nf_fw_upgrade.sh 20090717 test 1900"
	echo "============================================"
}

if [ "$1" = "help" ]
then
	print_help_msg
	exit
fi

echo "==================> Confirm Your Configuration <=================="
echo "Web Ra User F/S            [$DIR_TARGET_FILESYS_USR/$DIR_WEB_LANG]"
echo "Web Ra Release F/S         [$DIR_USER_FW_FILESYS/$DIR_WEB_LANG]"
echo "IMG_PATH_FW                [$IMG_PATH_FW]"
echo "IMG_NAME_UBOOT             [$IMG_NAME_UBOOT]"
echo "IMG_NAME_KERNEL            [$IMG_NAME_KERNEL]"
echo "IMG_NAME_FDT               [$IMG_NAME_FDT]"
echo "IMG_NAME_ATF               [$IMG_NAME_ATF]"
echo "IMG_NAME_LOADER            [$IMG_NAME_LOADER]"
echo "IMG_NAME_RAMDISK           [$IMG_NAME_RAMDISK]"
echo "IMG_NAME_MICOM             [$IMG_NAME_MICOM]"
echo "IMG_NAME_LOGO              [$IMG_NAME_LOGO]"

echo "DIR_TOOL                   [$DIR_TOOL]"

echo "DIR_USER_FILESYS           [$DIR_USER_FILESYS]"
echo "DIR_USER_FW_FILESYS        [$DIR_USER_FW_FILESYS]"

echo "DIR_TARGET_FILESYS_USR     [$DIR_TARGET_FILESYS_USR]"
echo "DIR_TARGET_FILESYS_NFDVR   [$DIR_TARGET_FILESYS_NFDVR]"

echo "DIR_CREATED                [$DIR_CREATED]"

echo "FILENAME_FW                [$FILENAME_FW]"
echo "FILENAME_YAFFS             [$FILENAME_YAFFS]"
echo "FILENAME_FILESYS_BACKUP    [$FILENAME_FILESYS_BACKUP]"
echo "FILENAME_IMG_BAKUP         [$FILENAME_IMG_BAKUP]"

echo "COPY_OPTION                [$COPY_OPTION]"

echo "MODEL                      [$FW_HEADER_MODEL]"
echo "VENDOR                     [$FW_HEADER_VENDOR]"
echo "LANG                       [$FW_HEADER_LANG]"
echo "OPTION                     [$FW_HEADER_OPTION]"
echo "VERSION                    [$FW_HEADER_VERSION]"

prompt_continue_question "firmware img file confirm"

ls -ll $IMG_NAME_UBOOT $IMG_NAME_KERNEL $IMG_NAME_FDT $IMG_NAME_ATF $IMG_NAME_LOADER $IMG_NAME_RAMDISK $IMG_NAME_MICOM $IMG_NAME_LOGO

if [ $? -ne 0 ]
then
	echo "### ERROR : Binary exist -> Fail."
	exit 1
fi

prompt_continue_question "firmware file exist check"

################# file existing check #################
if [ -e  $DIR_CREATED/$FILENAME_FW ]
then
	echo "====================================================="
	echo "Firmware file exist.. filename [$FILENAME_FW]"
	echo "====================================================="
else
	echo "[Firmware file not exist.. filename [$FILENAME_FW]]"
fi

##################### apply_new_lang_file #####################
cd $DIR_TOOL
#sh apply_new_lang.sh

#if [ $? = 0 ]
#then
#	echo "### apply_new_lang -> Success."
#else
#	echo "create_new_lang_file ret : "$?
#	echo "### ERROR : apply_new_lang -> Fail."
#	exit 1
#fi

################# copy usr/local/lib and nfdvr #################
#echo "==================> Next : file copy from $DIR_USER_FILESYS"
prompt_continue_question "file copy nfdvr from $target_fw_nfdvr_user_name usr/local/lib from $target_fw_usr_user_name"

cd $DIR_USER_FW_FILESYS

if [ $COPY_OPTION = "all" ]
then
	echo "[Copy usr/local/lib and nfdvr]"
	cp -a $DIR_TOOL/do_cp_*.sh $DIR_USER_FW_FILESYS
	bash do_cp_usr_list_from_target.sh
	bash do_cp_nfdvr_list_from_target.sh
	bash do_cp_module_list_from_target.sh
	let "status=1"
elif [ $COPY_OPTION = "usr" ]
then
	echo "[Copy Only usr/local/lib]"
	cp -a $DIR_TOOL/do_cp_*.sh $DIR_USER_FW_FILESYS
	bash do_cp_usr_list_from_target.sh
	let "status=2"
elif [ $COPY_OPTION = "nfdvr" ]
then
	echo "[Copy Only nfdvr]"
	cp -a $DIR_TOOL/do_cp_*.sh $DIR_USER_FW_FILESYS
	bash do_cp_nfdvr_list_from_target.sh
	let "status=3"
elif [ $COPY_OPTION = "no" ]
then
	let "status=0"
else
	exit
fi

if [ $status = 1 ]
then
#	cp_nmf_file		# mk_cp_file.sh in Novatek!!!
	cp_bmp_file

	rm $DIR_USER_FW_FILESYS/do_cp_*.sh
elif [ $status = 3 ]
then
#	cp_nmf_file
	cp_bmp_file

	rm $DIR_USER_FW_FILESYS/do_cp_*.sh
else
	echo "[No copy bmp file and web file]"
fi

cp_webra_file

##################### restore_org_lang_file #####################
cd $DIR_TOOL
#sh restore_org_lang.sh

#if [ $? = 0 ]
#then
#	echo "### restore_org_lang -> Success."
#else
#	echo "### ERROR : restore_org_lang0 -> Fail."
#	exit 1
#fi

cd $DIR_USER_FW_FILESYS
###############################################################

#echo "==================> Next : Nand Log File Copy"
prompt_continue_question "Nand Log File Copy"
#cp -av $DIR_USER_FILESYS/NFDVR/log/log_000_org.log $DIR_USER_FW_FILESYS/NFDVR/log/log_000.log

################# extract dev / tmp folder #################
if [ -f "$DIR_USER_FW_FILESYS/dev.tar.gz" ]
then
    tar xvfpz $DIR_USER_FW_FILESYS/dev.tar.gz
    rm $DIR_USER_FW_FILESYS/dev.tar.gz
fi

################# strip #################
prompt_pass_question "Strip!!!"
answer=$?

answer=1
if [ $answer = 1 ]
then
	echo "==================>   Strip Start   <=================="
	/opt/ivot/aarch64-ca53-linux-gnueabihf-8.4/bin/aarch64-ca53-linux-gnu-strip $DIR_USER_FW_FILESYS/NFDVR/nf_host
	cd $DIR_TOOL
	# prev
#	bash lib_strip.sh
	# fix for nvt
	cp -av lib_strip.sh.nvt.9833x $DIR_USER_FW_FILESYS/lib_strip.sh
	pushd .
	cd $DIR_USER_FW_FILESYS
	sh lib_strip.sh
	rm lib_strip.sh
	popd
	cd - 
	echo "==================>   Strip Finish   <=================="
else
	echo "You select to pass library strip"
fi

################# Delete Files #################
echo "==================>   Delete Files   <=================="
pushd .
cd $DIR_USER_FW_FILESYS
rm -rfv ./NFDVR/webra/nginx/lib/*.a
rm -rfv ./NFDVR/webra/nginx/lib/*.la
rm -rfv ./NFDVR/webra/nginx/luajit/lib/pkgconfig
rm -rfv ./NFDVR/webra/nginx/luajit/include
popd

#/sbin/ldconfig -f /etc/ld.so.conf -r $DIR_USER_FILESYS

################# Make Tar file #################
prompt_continue_question "make firmware filesystem tar file"

mkdir -p $DIR_CREATED

cd $DIR_USER_FW_FILESYS
cd ..
#tar cvfpz ./$FILENAME_FILESYS_BACKUP $DIR_USER_FW_FILESYS
#mv ./$FILENAME_FILESYS_BACKUP $DIR_CREATED

if [ $CURR_SERVER = "192.168.103.24" ] || [ $CURR_SERVER = "192.168.200.170" ]
then
	if [ "$FILESYS_TYPE" = "UBIFS" ]
	then
		prompt_continue_question "make ubifs image"
		###### make ubifs image ######
		mkfs.ubifs -F -x zlib -m $UBI_PAGE_SIZE -e $UBI_ERASE_BLK_SIZE -c $UBI_RW_MAX_LEB_COUNT -r $DIR_USER_FW_FILESYS -o $DIR_CREATED/$FILENAME_UBIFS

		###### create ubinize cfg file ######
		echo "[ubifs]"                            > $DIR_CREATED/$UBINIZE_CFG_NAME
		echo "mode=ubi"                           >> $DIR_CREATED/$UBINIZE_CFG_NAME
		echo "image="$DIR_CREATED/$FILENAME_UBIFS >> $DIR_CREATED/$UBINIZE_CFG_NAME
		echo "vol_id=0"                           >> $DIR_CREATED/$UBINIZE_CFG_NAME
		echo "vol_size="$UBI_VOLUME_SIZE          >> $DIR_CREATED/$UBINIZE_CFG_NAME
		echo "vol_type=dynamic"                   >> $DIR_CREATED/$UBINIZE_CFG_NAME
		echo "vol_name=rootfs"                    >> $DIR_CREATED/$UBINIZE_CFG_NAME
		echo "vol_flags=autoresize"               >> $DIR_CREATED/$UBINIZE_CFG_NAME

		###### make ubi image ######
		ubinize -o $DIR_CREATED/$FILENAME_UBI -m $UBI_PAGE_SIZE -p $UBI_BLK_SIZE \
				-s $UBI_PAGE_SIZE $DIR_CREATED/$UBINIZE_CFG_NAME

		echo "Mode Change [$DIR_CREATED/$FILENAME_UBI]"
		chmod 755 $DIR_CREATED/$FILENAME_UBI

		prompt_continue_question "make firmware image file"
		$DIR_TOOL/mkfwimage_ubifs_24 -u $IMG_NAME_UBOOT -k $IMG_NAME_KERNEL -f $DIR_CREATED/$FILENAME_UBI \
				--outfilename=$DIR_CREATED/$FILENAME_FW --model=$FW_HEADER_MODEL --vendor=$FW_HEADER_VENDOR \
				--lang=$FW_HEADER_LANG --option=$FW_HEADER_OPTION --version=$FW_HEADER_VERSION
	elif [ "$FILESYS_TYPE" = "ext4" ]
	then
		$DIR_TOOL/make_ext4fs -l $FILESYS_VOLUME_SIZE -s $DIR_CREATED/$FILENAME_EXT4 $DIR_USER_FW_FILESYS
		echo $FW_HEADER_MODEL
		prompt_continue_question "make firmware image file"
		$DIR_TOOL/mkfwimage_ext4.24 -u $IMG_NAME_UBOOT -k $IMG_NAME_KERNEL -f $DIR_CREATED/$FILENAME_EXT4 \
			--outfilename=$DIR_CREATED/$FILENAME_FW --model=$FW_HEADER_MODEL --vendor=$FW_HEADER_VENDOR \
			--lang=$FW_HEADER_LANG --option=$FW_HEADER_OPTION --version=$FW_HEADER_VERSION
	else
		echo "Not Support Filesystem!!"
		exit
	fi
elif [ $CURR_SERVER = "192.168.101.25" ] || [ $CURR_SERVER = "192.168.200.95" ] || [ $CURR_SERVER = "192.168.101.18" ]
then
		prompt_continue_question "make ubifs image for novatek server"
		###### make ubifs image ######
		mkfs.ubifs -F --squash-uids -x $UBI_COMPRESS_MODE -m $UBI_PAGE_SIZE -e $UBI_ERASE_BLK_SIZE \
					-c $UBI_RW_MAX_LEB_COUNT -r $DIR_USER_FW_FILESYS -o $DIR_CREATED/$FILENAME_UBIFS

		###### create ubinize cfg file ######
		echo "[ubifs]"                            > $DIR_CREATED/$UBINIZE_CFG_NAME
		echo "mode=ubi"                           >> $DIR_CREATED/$UBINIZE_CFG_NAME
		echo "image="$DIR_CREATED/$FILENAME_UBIFS >> $DIR_CREATED/$UBINIZE_CFG_NAME
		echo "vol_id=0"                           >> $DIR_CREATED/$UBINIZE_CFG_NAME
		echo "vol_size="$UBI_VOLUME_SIZE          >> $DIR_CREATED/$UBINIZE_CFG_NAME
		echo "vol_type=dynamic"                   >> $DIR_CREATED/$UBINIZE_CFG_NAME
		echo "vol_name=rootfs"                    >> $DIR_CREATED/$UBINIZE_CFG_NAME

		###### make ubi image ######
		ubinize -o $DIR_CREATED/$FILENAME_UBI -m $UBI_PAGE_SIZE -p $UBI_BLK_SIZE \
							-s $UBI_PAGE_SIZE $DIR_CREATED/$UBINIZE_CFG_NAME

		echo "Mode Change [$DIR_CREATED/$FILENAME_UBI]"
		chmod 755 $DIR_CREATED/$FILENAME_UBI

		prompt_continue_question "make firmware image file for nt9833x"
		$DIR_TOOL/mkfwimage_ubifs.nvt.9833x -u $IMG_NAME_UBOOT -k $IMG_NAME_KERNEL -f $DIR_CREATED/$FILENAME_UBI \
					-d $IMG_NAME_FDT -a $IMG_NAME_ATF -b $IMG_NAME_LOGO -l $IMG_NAME_LOADER \
					-r $IMG_NAME_RAMDISK -m $IMG_NAME_MICOM \
					--outfilename=$DIR_CREATED/$FILENAME_FW --model=$FW_HEADER_MODEL \
					--vendor=$FW_HEADER_VENDOR --lang=$FW_HEADER_LANG \
					--option=$FW_HEADER_OPTION --version=$FW_HEADER_VERSION
else
	if [ "$FILESYS_TYPE" = "UBIFS" ]
	then
		prompt_continue_question "make ubifs image"
		###### make ubifs image ######
		mkfs.ubifs -F --squash-uids -x $UBI_COMPRESS_MODE $UBI_PAGE_SIZE -e $UBI_ERASE_BLK_SIZE 
				-c $UBI_RW_MAX_LEB_COUNT -r $DIR_USER_FW_FILESYS -o $DIR_CREATED/$FILENAME_UBIFS

		###### create ubinize cfg file ######
		echo "[ubifs]"                            > $DIR_CREATED/$UBINIZE_CFG_NAME
		echo "mode=ubi"                           >> $DIR_CREATED/$UBINIZE_CFG_NAME
		echo "image="$DIR_CREATED/$FILENAME_UBIFS >> $DIR_CREATED/$UBINIZE_CFG_NAME
		echo "vol_id=0"                           >> $DIR_CREATED/$UBINIZE_CFG_NAME
		echo "vol_size="$UBI_VOLUME_SIZE          >> $DIR_CREATED/$UBINIZE_CFG_NAME
		echo "vol_type=dynamic"                   >> $DIR_CREATED/$UBINIZE_CFG_NAME
		echo "vol_name=rootfs"                    >> $DIR_CREATED/$UBINIZE_CFG_NAME
		echo "vol_flags=autoresize"               >> $DIR_CREATED/$UBINIZE_CFG_NAME
		
		###### make ubi image ######
		$DIR_TOOL/ubinize -o $DIR_CREATED/$FILENAME_UBI -m $UBI_PAGE_SIZE -p $UBI_BLK_SIZE \
							-s $UBI_PAGE_SIZE $DIR_CREATED/$UBINIZE_CFG_NAME

		echo "Mode Change [$DIR_CREATED/$FILENAME_UBI]"
		chmod 755 $DIR_CREATED/$FILENAME_UBI

		prompt_continue_question "make firmware image file"
		$DIR_TOOL/mkfwimage_ubifs -u $IMG_NAME_UBOOT -k $IMG_NAME_KERNEL -f $DIR_CREATED/$FILENAME_UBI \
				--outfilename=$DIR_CREATED/$FILENAME_FW --model=$FW_HEADER_MODEL --vendor=$FW_HEADER_VENDOR \
				--lang=$FW_HEADER_LANG --option=$FW_HEADER_OPTION --version=$FW_HEADER_VERSION
	elif [ "$FILESYS_TYPE" = "ext4" ]
	then
		$DIR_TOOL/make_ext4fs -l $FILESYS_VOLUME_SIZE -s $DIR_CREATED/$FILENAME_EXT4 $DIR_USER_FW_FILESYS
		echo $FW_HEADER_MODEL
		prompt_continue_question "make firmware image file"
		$DIR_TOOL/mkfwimage_ext4 -u $IMG_NAME_UBOOT -k $IMG_NAME_KERNEL -f $DIR_CREATED/$FILENAME_EXT4 \
			--outfilename=$DIR_CREATED/$FILENAME_FW --model=$FW_HEADER_MODEL --vendor=$FW_HEADER_VENDOR \
			--lang=$FW_HEADER_LANG --option=$FW_HEADER_OPTION --version=$FW_HEADER_VERSION
	else
		echo "Not Support Filesystem!!"
		exit
	fi
fi

if [ $? -ne 0 ]
then
	echo "### ERROR  Binary Image Write Error"
	exit 1
fi


echo "Mode Change [$DIR_CREATED/$FILENAME_FW]"
chmod 755 $DIR_CREATED/$FILENAME_FW

cd $IMG_PATH_FW
sleep 1
echo "Make Tar Files for Binary"
tar cvfPz $FILENAME_IMG_BAKUP $IMG_NAME_UBOOT $IMG_NAME_KERNEL $IMG_NAME_FDT $IMG_NAME_ATF $IMG_NAME_LOADER $IMG_NAME_LOGO \
			$IMG_NAME_RAMDISK $IMG_NAME_MICOM
mv $FILENAME_IMG_BAKUP $DIR_CREATED


################# copy env file #################
cp -a $DIR_TOOL/fw_env_var.mk $DIR_CREATED/fw_env_var.mk

############# move release log file ################
mv $DIR_TOOL/release_log.txt $DIR_CREATED/release_log.txt

################ make nf_host dump file ################
#pushd .
#echo "Dump NF_HOST"
#cd $DIR_USER_FILESYS/NFDVR/src
#/opt/ivot/aarch64-ca53-linux-gnueabihf-8.4/bin/aarch64-ca53-linux-gnu-objdump -S nf_host > nfhost_dump_$FW_PARAM_VER_NAME
#tar cvfz $NFHOST_DUMP nfhost_dump_$FW_PARAM_VER_NAME
#mkdir -p $DIR_NFHOST_DUMP/$NFHOST_DUMP/
#cp -av $NFHOST_DUMP $DIR_NFHOST_DUMP/$NFHOST_DUMP/
#rm nfhost_dump*
#popd


################ copy nf_host file ################
pushd .
echo "NF_HOST(ORG)"
cd $DIR_USER_FILESYS/NFDVR/src
cp nf_host nfhost_org_$FW_PARAM_VER_NAME
tar cvfz $NFHOST_DUMP nfhost_org_$FW_PARAM_VER_NAME
mkdir -p $DIR_NFHOST_DUMP/$NFHOST_DUMP/
cp -av $NFHOST_DUMP $DIR_NFHOST_DUMP/$NFHOST_DUMP/
rm nfhost_org*
rm nfhost_dump*
popd

################# make NBS (Squashfs NBN) #################
echo "==================> make NBS start <=================="
mkdir -p $NBS_PATH
#cp -a $DIR_CREATED/${FW_PARAM_VER_NAME}.nbn $NBS_PATH/$NBS_NBN_NAME
cp -a $DIR_CREATED/$FILENAME_FW $NBS_PATH/$NBS_NBN_NAME
$DIR_TOOL/mksquashfs $NBS_PATH/$NBS_NBN_NAME $NBS_PATH/$NBS_NAME
#$DIR_TOOL/mksquashfs $DIR_CREATED/$FILENAME_UBI $NBS_PATH/$NBS_NAME
rm $NBS_PATH/$NBS_NBN_NAME
echo "==================> make NBS end <=================="

# Size Check!!
FW_FILENAME=$NBS_PATH/$NBS_NAME
FW_FILESIZE=$(stat -c%s "$FW_FILENAME")
FW_FILESIZE_LIMIT=233832448	# 223M

if [ $FW_FILESIZE -gt $FW_FILESIZE_LIMIT ]
then
	echo -e

	result=${DIR_CREATED%/*}	
	rm -rf $result
	
	echo -e
	
	echo "FW Filename [$NBS_PATH/$NBS_NAME]"
	echo -e
	
	echo "Please Check FW File Size.. Size Over [ $FW_FILESIZE (FW Size) > $FW_FILESIZE_LIMIT (Limited Size) ]"

	echo -e

	echo "Delete [$result]"
	
	echo -e

	while : 
		do echo "For stopping fw script.. Press [CTRL+C] to stop.." 
		sleep 1 
	done
fi

# for 2nd version -> blocked by pakkhman : 20190917
#if [ $FW_PARAM_VERSION_2ND != "40300" ] || [ $FW_PARAM_VERSION_2ND != "48100"  ]
#then
#	echo "==================> Create 2nd version name FW <=================="
#	echo "==================> $FW_PARAM_2ND_VER_NAME <=================="
##	cp -a $DIR_CREATED/${FW_PARAM_VER_NAME}.nbn $DIR_CREATED/${FW_PARAM_2ND_VER_NAME}.nbn
#	cp -a $DIR_CREATED/$FILENAME_FW $DIR_CREATED/${FW_PARAM_2ND_VER_NAME}.nbn
#	cp -a $NBS_PATH/${FW_PARAM_VER_NAME}.bin $NBS_PATH/${FW_PARAM_2ND_VER_NAME}.bin
#fi

# for NBN
pushd .
cd $DIR_CREATED

if [ "$FILESYS_TYPE" = "UBIFS" ]
then
	md5sum -b $FILENAME_UBI > ${FILENAME_UBI}.md5
	md5sum -b $FILENAME_FW > $FILENAME_FW.md5
elif [ "$FILESYS_TYPE" = "ext4" ]
then
	md5sum -b $FILENAME_EXT4 > ${FILENAME_EXT4}.md5
	md5sum -b $FILENAME_FW > $FILENAME_FW.md5
else
	echo "FILESYS_TYPE Type Error!!"
	exit 1
fi

popd

# for .bin
pushd .
cd $NBS_PATH
md5sum -b $NBS_NAME > $NBS_NAME.md5
popd

# for 2nd version -> blocked by pakkhman : 20190917
#pushd .
#cd $DIR_CREATED
#if [ $FW_PARAM_VERSION_2ND != "40300" ] || [ $FW_PARAM_VERSION_2ND != "48100"  ]
#then
#	echo "Debug!!  2nd_ver_name -> ${FW_PARAM_2ND_VER_NAME}"
#	md5sum -b ${FW_PARAM_2ND_VER_NAME}.nbn > ${FW_PARAM_2ND_VER_NAME}.nbn.md5

#	echo "Debug!!  path -> $NBS_PATH"
#	echo "Debug!!  2nd_ver_name_bin -> ${FW_PARAM_2ND_VER_NAME}"
#	md5sum -b $NBS_PATH/$FW_PARAM_2ND_VER_NAME.bin > $NBS_PATH/$FW_PARAM_2ND_VER_NAME.bin.md5
#fi
#popd

################### Making postrose.sh ###################
curdir2=`pwd`
cd $DIR_TOOL
source ./mk_postrose.sh
cd $curdir2
##########################################################

################# fw file dump #################
echo "==================> Firmware file dump start <=================="
$DIR_TOOL/fw_file_dump $DIR_CREATED/$FILENAME_FW > $DIR_CREATED/$FILENAME_LOG
echo "==================> Firmware file dump finish <=================="

