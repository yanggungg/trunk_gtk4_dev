user_root=$(pwd)/../../../../..
user_target=$(pwd)/../../../..
user_nfdvr=${user_target}/NFDVR/

nvt_fdt_path=`awk 'NR==1' $fwtype_info | awk -F= '{print $2}'`
img_uboot_path=`awk 'NR==2' $fwtype_info | awk -F= '{print $2}'`
kernel_path=`awk 'NR==3' $fwtype_info | awk -F= '{print $2}'`
atf_path=`awk 'NR==4' $fwtype_info | awk -F= '{print $2}'`
loader_path=`awk 'NR==5' $fwtype_info | awk -F= '{print $2}'`
ramdisk_path=`awk 'NR==6' $fwtype_info | awk -F= '{print $2}'`
micom_path=`awk 'NR==7' $fwtype_info | awk -F= '{print $2}'`
rootfs_path=`awk 'NR==8' $fwtype_info | awk -F= '{print $2}'`

logo_path=`awk 'NR==1' $vendor_info | awk -F= '{print $2}'`

IMG_NAME_FDT="${user_nfdvr}RELEASE_BINARY/${nvt_fdt_path}"
IMG_NAME_UBOOT="${user_nfdvr}RELEASE_BINARY/${img_uboot_path}"
IMG_NAME_KERNEL="${user_nfdvr}RELEASE_BINARY/${kernel_path}"
IMG_NAME_ATF="${user_nfdvr}RELEASE_BINARY/${atf_path}"
IMG_NAME_LOADER="${user_nfdvr}RELEASE_BINARY/${loader_path}"
IMG_NAME_RAMDISK="${user_nfdvr}RELEASE_BINARY/${ramdisk_path}"
IMG_NAME_MICOM="${user_nfdvr}RELEASE_BINARY/${micom_path}"
IMG_NAME_LOGO="${user_nfdvr}RELEASE_BINARY/${logo_path}"

###### Define F/W VER ######
FW_PARAM_VER_NAME=$FW_PARAM_MAJOR.$FW_PARAM_PROTO.$FW_PARAM_MINOR.$FW_PARAM_VENDOR
FW_PARAM_2ND_VER_NAME=$FW_PARAM_VERSION_2ND.$FW_PARAM_PROTO.$FW_PARAM_MINOR.$FW_PARAM_VENDOR

###### Define BMP ######
dir_fw_bmp=data/gui/bmp

DIR_BMP_IPX_D1=$dir_fw_bmp/OTM/D1/
DIR_BMP_IPX_4D1=$dir_fw_bmp/OTM/4D1/

###### 5. Define Webra ######
DIR_WEB=NFDVR/webra

###### Define FW Dir and FW File Name ######
DIR_TOOL=$(pwd)

target_fw_usr_user_name=$USER
target_fw_nfdvr_user_name=$USER

DIR_USER_FILESYS=$user_target

DIR_TARGET_FILESYS_USR=$user_target
DIR_TARGET_FILESYS_NFDVR=$user_nfdvr

DIR_USER_FW_FILESYS=$user_root/release_fs_nt9833x

DIR_USER_NMF_PATH=$DIR_USER_FILESYS/NFDVR/lib/nmf
DIR_USER_FW_NMF_PATH=$DIR_USER_FW_FILESYS/NFDVR/lib/nmf

DIR_CREATED=$user_root/fw_release/$1/$2/$FW_PARAM_VER_NAME

DIR_NFHOST_DUMP=$user_root/fw_release/nfhost_dump/$1
NFHOST_DUMP=nfhost_dump_$FW_PARAM_VER_NAME.tar.gz


FILESYS_TYPE=UBIFS
###### UBIFS ######
UBI_COMPRESS_MODE=lzo
UBI_PAGE_SIZE=2048
UBI_ERASE_BLK_SIZE=126976
UBI_BLK_SIZE="128KiB"		# 131072
UBI_RW_MAX_LEB_COUNT=1774
UBI_VOLUME_SIZE=`expr $UBI_ERASE_BLK_SIZE \* $UBI_RW_MAX_LEB_COUNT`
#UBI_VOLUME_SIZE=$UBI_ERASE_BLK_SIZE*$UBI_RW_MAX_LEB_COUNT
UBINIZE_CFG_NAME=ubinize.cfg
FILENAME_UBIFS=$FW_PARAM_VER_NAME.UBIFS.img

## For EXT4
#FILESYS_TYPE=ext4
FILESYS_VOLUME_SIZE=2040M

FILENAME_LOG=$FW_PARAM_VER_NAME.log
FILENAME_FW=$FW_PARAM_VER_NAME.nbn
#FILENAME_YAFFS=$FW_PARAM_VER_NAME.img
FILENAME_UBI=$FW_PARAM_VER_NAME.img
FILENAME_EXT4=$FW_PARAM_VER_NAME.img
FILENAME_FILESYS_BACKUP=backup_fs_$FW_PARAM_VER_NAME.tar.gz
FILENAME_IMG_BAKUP=backup_img_$FW_PARAM_VER_NAME.tar.gz
FILENAME_VER_CONF=$DIR_USER_FW_FILESYS/NFDVR/data/nf_sysdb_version.conf

###### Define copy option ######
COPY_OPTION=all

FW_HEADER_VENDOR=$FW_PARAM_VENDOR
FW_HEADER_LANG=English
FW_HEADER_OPTION=
FW_HEADER_VERSION=$FW_PARAM_MAJOR.$FW_PARAM_PROTO.$FW_PARAM_MINOR.$FW_PARAM_VENDOR

#### set path of packaging filesystem: FIXME ####
SVN_PACKAGING_FILESYS=$rootfs_path
DIR_PACKAGING_FILESYS=$SVN_PACKAGING_FILESYS

#### NBS ####
NBS_PATH=$DIR_CREATED/NBS
NBS_NBN_NAME=38100.nbn
NBS_NAME=$FW_PARAM_VER_NAME.bin
