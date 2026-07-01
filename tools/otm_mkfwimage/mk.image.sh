#!/bin/sh


DESC_UBOOT=u-boot
FSRC_UBOOT=u-boot-nand_lp.bin
FDST_UBOOT=u-boot.image

DESC_DTB=dtb
FSRC_DTB=mpc8315erdb.dtb
FDST_DTB=dtb.image

FDST_KNL=uImage

FSRC_YF2=.otmroot
FDST_YF2=otm.app.yaffs2


# MODEL		: OTM=16
FD_MODEL=16

# CNANNEL	: 4CH=1, 8CH=2, 9CH=3
FD_CHNR=3

# TYPE		: STANDALONE=1, COMBO=2
FD_TYPE=1

# RESERVED	: 0
FD_RSV=0

# PROTOCOL
FD_PTC=1

# MINOR
FD_MINOR=$1

# UI+OEM CODE
FD_UIOEM=1200

F_FWVER=${FD_MODEL}${FD_CHNR}${FD_TYPE}${FD_RSV}.${FD_PTC}.${FD_MINOR}.${FD_UIOEM}
F_FWIMG=${F_FWVER}.nbn

F_SYSDB=nf_sysdb_version.conf


usage() {
	echo
	echo "usage : $0 <FW_MINOR>"
	echo "    FW_MINOR is release number of firmware."
	echo
	exit
}


make_version() {
	cat $F_SYSDB | sed "s/XXX/$F_FWVER/g" > $FSRC_YF2/NFDVR/data/$F_SYSDB
}

make_yaffs2() {
	echo "Get OTMROOT"
	[ -e $FSRC_YF2 ] && rm -rf $FSRC_YF2
	svn export http://consus.intellix.co.kr/svn/dvr/otm/trunk/otm_filesys $FSRC_YF2
	cd $FSRC_YF2
	tar -xzvf dev.tar.gz
	rm -rf dev.tar.gz
	cd -

	make_version

	echo "Make Yaffs2"
	./mkyaffs2image.ppc $FSRC_YF2 $FDST_YF2 convert
	chmod 0666 $FDST_YF2
}



PG_MKIG=/opt/freescale/ltib/usr/bin/mkimage
PG_MKFW=./mkfwimage

[ "$USER" != "root" ] && echo "You MUST execute ROOT" && exit

[ ! $1 ] && usage $*
[ ! -e "$FSRC_UBOOT" ] && echo "File not found : $FSRC_UBOOT" && RV=1
[ ! -e "$FSRC_DTB" ] &&   echo "File not found : $FSRC_DTB"   && RV=1
[ ! -e "$FDST_KNL" ] &&   echo "File not found : $FDST_KNL"   && RV=1

[[ "$RV" -eq "1" ]] && exit



rm -rf $FDST_UBOOT $FDST_DTB $F_FWIMG $FDST_YF2

make_yaffs2

[ ! -e "$FDST_YF2" ] &&   echo "File not found : $FDST_YF2"   && exit

$PG_MKIG -A ppc -O linux -a 00000000 -e 00000000 -n u-boot_image -d $FSRC_UBOOT $FDST_UBOOT
$PG_MKIG -A ppc -O linux -a 00000000 -e 00000000 -n dtb_image -d $FSRC_DTB $FDST_DTB

$PG_MKFW -e -b non_logo -u $FDST_UBOOT -d $FDST_DTB -k $FDST_KNL -f $FDST_YF2 \
		--outfilename=$F_FWIMG --model=otm --vendor=itx --lang=multi --version="1.0"

md5sum -b ${F_FWIMG} > ${F_FWIMG}.md5

sudo chmod 0666 $F_FWIMG
rm -f *.image 
#$FSRC_YF2
