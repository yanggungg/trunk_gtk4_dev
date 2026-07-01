#! /bin/bash

source ./fw_env_var.mk
clog="packinfo.log"

echo "echo \"=========================================================================================================\"" >> $DIR_TOOL/postrose.sh
if [ "$FW_PROJECT_CP" != "" ];
then
	tg_project=$FW_PROJECT_CP;
else
	mj=`echo $FW_HEADER_VERSION | awk -F. '{print $3}' | awk '{r=substr($0, 3, 1); print r}'`
	mn=`echo $FW_HEADER_VERSION | awk -F. '{print $3}' | awk '{r=substr($0, 4, 1); print r}'`
	tg_project="CP$mj.$mn";
fi
echo "PROJECT_CP="$tg_project;

unit=`echo $FW_HEADER_VERSION | awk -F. '{print $1}' | awk '{r=substr($0, 3, 1); print r}' | awk '{if($0 == "1") {print "04"} else {if($0 == "2") {print "08"} else {if($0 == "3") {print "16" } else {print "32"}}}}'`
model_code=`echo $FW_HEADER_VERSION | awk -F. '{print $1}' | awk '{r=substr($0, 1, 2); print r}'`
tg_beta_dir=`curl -s http://192.168.200.5/rose/get_beta_dir.php?model_code=$model_code\&unit=$unit\&minor=$FW_PARAM_MINOR\&project=$tg_project`

echo "unit=$unit" >> $DIR_TOOL/postrose.sh
echo "tg_project=\"$tg_project\"" >> $DIR_TOOL/postrose.sh
echo "tg_beta_dir=\"$tg_beta_dir\"" >> $DIR_TOOL/postrose.sh
echo "tg_addr=192.168.200.254" >> $DIR_TOOL/postrose.sh

vdr=$(echo $FW_PARAM_VENDOR | sed -e 's/[^0-9]//g')
if [ $vdr -eq 60 ]; then
	# only for KPS
	
	_version=$FW_PARAM_VERSION_2ND
	if [ "$PKG_DATE" = "" ]; then
		_date=`date +%y%m%d`
	else
		_date=$PKG_DATE
	fi
	_newName=${_fn_model}_${_version}_${_date}

	echo "sr_path=$DIR_CREATED/$_newName.nbn" >> $DIR_TOOL/postrose.sh

	fwver=$_newName
else
	echo "sr_path=$DIR_CREATED/$FILENAME_FW" >> $DIR_TOOL/postrose.sh

	fwver=$FW_PARAM_VER_NAME
fi

#######################################################
# code for packaging info

#echo -n $pkmodel"|" >> $clog
echo -n $model_code"|" >> $clog
echo -n $tg_project"|" >> $clog
#vendor=`curl -s http://192.168.200.5/rose/get_vendor.php?vcode=$vdr`
vendor=$vdr
echo -n $vendor"|" >> $clog
echo -n `echo $unit | seq -f"%02g" $unit $unit`"|" >> $clog
echo -n $fwver"|" >> $clog
echo  $tg_beta_dir >> $clog

#######################################################

echo "echo \"POSTROSE] Target directory making...\"" >> $DIR_TOOL/postrose.sh
echo "ssh \$tg_addr mkdir -p \$tg_beta_dir" >> $DIR_TOOL/postrose.sh

echo "echo \"POSTROSE] FW file transfering...\"" >> $DIR_TOOL/postrose.sh
echo "echo \"POSTROSE] src=\$sr_path\"" >> $DIR_TOOL/postrose.sh
echo "echo \"POSTROSE] tgt=\$tg_addr:\$tg_beta_dir\"" >> $DIR_TOOL/postrose.sh
echo "scp \$sr_path \$tg_addr:\$tg_beta_dir" >> $DIR_TOOL/postrose.sh

echo "echo \"POSTROSE] src=\$sr_path.md5\"" >> $DIR_TOOL/postrose.sh
echo "echo \"POSTROSE] tgt=\$tg_addr:\$tg_beta_dir\"" >> $DIR_TOOL/postrose.sh
echo "scp \$sr_path.md5 \$tg_addr:\$tg_beta_dir" >> $DIR_TOOL/postrose.sh

if [ $vdr -eq 30 ]; then
	echo "sr_path=$DIR_CREATED_NBE/$_newName.nbe" >> $DIR_TOOL/postrose.sh

	echo "echo \"POSTROSE] src=\$sr_path\"" >> $DIR_TOOL/postrose.sh
	echo "echo \"POSTROSE] tgt=\$tg_addr:\$tg_beta_dir\"" >> $DIR_TOOL/postrose.sh
	echo "scp \$sr_path \$tg_addr:\$tg_beta_dir" >> $DIR_TOOL/postrose.sh

	echo "echo \"POSTROSE] src=\$sr_path.md5\"" >> $DIR_TOOL/postrose.sh
	echo "echo \"POSTROSE] tgt=\$tg_addr:\$tg_beta_dir\"" >> $DIR_TOOL/postrose.sh
	echo "scp \$sr_path.md5 \$tg_addr:\$tg_beta_dir" >> $DIR_TOOL/postrose.sh
fi

echo "echo \"POSTROSE] Done.\"" >> $DIR_TOOL/postrose.sh
echo "echo \"=========================================================================================================\"" >> $DIR_TOOL/postrose.sh
