#!/bin/bash

source ./fw_env_var.mk

DIR_CUR=$(pwd)

function mk_usr_list {

	tar cvfP $DIR_CUR/fw.img --index-file=$DIR_CUR/fw_usr_list_back.img $DIR_USER_FW_FILESYS/usr/local/lib $DIR_USER_FW_FILESYS/usr/lib \
			$DIR_USER_FW_FILESYS/etc/ld.so.conf $DIR_USER_FW_FILESYS/NFDVR/onvif/lighttpd/sbin/lighttpd $DIR_USER_FW_FILESYS/NFDVR/onvif/lighttpd/htdocs/cgi-bin/onvif-main.fcgi $DIR_USER_FW_FILESYS/usr/local/etc/zabbix_agentd.conf
#										  $DIR_USER_FW_FILESYS/usr/local/bin/Xfbdev


	length=${#DIR_USER_FW_FILESYS}
	let "length=$length +2"

	cat fw_usr_list_back.img | cut -c $length-  > fw_usr_list.img

	awk -v tgdir=$DIR_TARGET_FILESYS_USR '{print "cp -f " tgdir"/"$1 " ./"$1 }' fw_usr_list.img  > do_cp_usr_list_from_target.sh

	rm fw.img fw_usr_list_back.img fw_usr_list.img
}

function mk_nfdvr_list {

	tar cvfP $DIR_CUR/fw_nfdvr.img --exclude $DIR_USER_FW_FILESYS/NFDVR/data/gui/bmp \
		--exclude $DIR_USER_FW_FILESYS/NFDVR/data/nf_sysdb_*.conf \
		--exclude $DIR_USER_FW_FILESYS/NFDVR/webra \
		--exclude $DIR_USER_FW_FILESYS/NFDVR/data/web \
		--index-file=$DIR_CUR/fw_nfdvr_list_back.img $DIR_USER_FW_FILESYS/NFDVR
#		--exclude $DIR_USER_FW_NMF_PATH --index-file=$DIR_CUR/fw_nfdvr_list_back.img $DIR_USER_FW_FILESYS/NFDVR

	length=${#DIR_USER_FW_FILESYS}
	let "length=$length +2"
	cat fw_nfdvr_list_back.img | cut -c $length-  > fw_nfdvr_list.img

#	awk -v tgdir=$DIR_TARGET_FILESYS_NFDVR '{gsub(/[][^$*?+{}\\()|]/, "\\\\&", $1); print "cp -df " tgdir"/"$1 " ./"$1 }' fw_nfdvr_list.img  > do_cp_nfdvr_list_from_target.sh

	awk -v tgdir=$DIR_TARGET_FILESYS_USR '{gsub(/[][^$*?+{}\\()|]/, "\\\\&", $1); print "cp -df " tgdir"/"$1 " ./"$1 }' fw_nfdvr_list.img  > do_cp_nfdvr_list_from_target.sh
	rm fw_nfdvr.img fw_nfdvr_list_back.img fw_nfdvr_list.img
}

function mk_module_list {
	tar cvfP $DIR_CUR/fw_module.img --index-file=$DIR_CUR/fw_module_list_back.img $DIR_USER_FW_FILESYS/lib

	length=${#DIR_USER_FW_FILESYS}
	let "length=$length +2"
	cat fw_module_list_back.img | cut -c $length-  > fw_module_list.img

	awk -v tgdir=$DIR_TARGET_FILESYS_USR '{gsub(/[][^$*?+{}\\()|]/, "\\\\&", $1); print "cp -df " tgdir"/"$1 " ./"$1 }' fw_module_list.img  > do_cp_module_list_from_target.sh
	rm fw_module.img fw_module_list_back.img fw_module_list.img
}

if [ "$1" = "usr" ]
then
	mk_usr_list
elif [ "$1" = "nfdvr" ]
then
	rm $DIR_USER_FW_FILESYS/NFDVR/.fonts.cache-1
	rm $DIR_USER_FW_FILESYS/NFDVR/.gstreamer-0.10
	rm $DIR_USER_FW_FILESYS/NFDVR/webra/lighttpd/htdocs/language/*
	rm $DIR_USER_FW_FILESYS/NFDVR/webra/lighttpd/htdocs/html/*
	#rm -rf $DIR_USER_FW_FILESYS/NFDVR/webra/lighttpd/htdocs/scripts

	mk_nfdvr_list
elif [ "$1" = "modules" ]
then
	mk_module_list
else
	echo "sh mk_cp_file [usr] or sh mk_cp_file [nfdvr]"
fi
