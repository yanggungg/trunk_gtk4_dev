#! /bin/bash

source ./jsonhelper.sh

url="URL"
rev="Last Changed Rev"

clog="packinfo.log"
#count=0

export LC_ALL=C
fb=`svn info ../../../../ | grep "$url" | awk -F": " '{print $2}'`
fr=`svn info ../../../../ | grep "$rev" | awk -F": " '{print $2}'`
bn=`svn info ../../../ | grep "$url" | awk -F'/' '{print $NF}'`
hb=`svn info ../../../ | grep "$url" | awk -F": " '{print $2}'`
hr=`svn info ../../../ | grep "$rev" | awk -F": " '{print $2}'`
if [ -d ../../../webra2 ]; then
	wb1=`svn info ../../../webra1 | grep "$url" | awk -F": " '{print $2}'`
	wr1=`svn info ../../../webra1 | grep "$rev" | awk -F": " '{print $2}'`
	wb2=`svn info ../../../webra2 | grep "$url" | awk -F": " '{print $2}'`
	wr2=`svn info ../../../webra2 | grep "$rev" | awk -F": " '{print $2}'`
else
	wb1=`svn info ../../../webra | grep "$url" | awk -F": " '{print $2}'`
	wr1=`svn info ../../../webra | grep "$rev" | awk -F": " '{print $2}'`
	wb2=""
	wr2=""
fi


read line < $clog
project_cp=`echo $line | awk -F'|' '{print $2}'`

model_list=""
while read line  
do  
	model=`echo $line | awk -F'|' '{print $1}'`
	model=`curl -s http://192.168.200.5/rose/get_model.php?model_code=$model`
	echo $model_list | grep -w ${model} > /dev/null
	if [ $? -eq 1 ]; then
		model_list=${model_list}","${model}
	fi
done < $clog
model_list=$(echo $model_list | sed -e 's/^,//')
#echo $model_list

vnd_list=""
while read line  
do  
	vendor=`echo $line | awk -F'|' '{print $3}'`
	vendor=`curl -s http://192.168.200.5/rose/get_vendor.php?vcode=$vendor`
	echo $vnd_list | grep -w "${vendor}" > /dev/null
	if [ $? -eq 1 ]; then
		vnd_list=${vnd_list}","${vendor}
	fi
done < $clog
vnd_list=$(echo $vnd_list | sed -e 's/^,//')
#echo $vnd_list
user=`whoami`

new_json_file "packaging.json"

add_json_object
	add_json_object_stringvalue "Project_CP" $project_cp
	add_json_object_stringvalue "Branch Name" $bn
	add_json_object_stringvalue "User" $user
	add_json_object_stringvalue "Vendor List" "$vnd_list"
	add_json_object_stringvalue "Model List" $model_list
	add_json_object_stringvalue "Filesystem branch" $fb
	add_json_object_stringvalue "Filesystem rev" $fr
	add_json_object_stringvalue "Host branch" $hb
	add_json_object_stringvalue "Host rev" $hr
	add_json_object_stringvalue "Webra1 branch" $wb1
	add_json_object_stringvalue "Webra1 rev" $wr1
	add_json_object_stringvalue "Webra2 branch" $wb2
	add_json_object_stringvalue "Webra2 rev" $wr2

	add_json_object_emptyvalue "FW info"
		add_json_array

#		count=0
		while read line  
		do  
#			count=$(($count + 1))

			add_json_object

			model=`echo $line | awk -F'|' '{print $1}'`
			vendor=`echo $line | awk -F'|' '{print $3}'`
			unit=`echo $line | awk -F'|' '{print $4}'`
			fwver=`echo $line | awk -F'|' '{print $5}'`
			fwpath=`echo $line | awk -F'|' '{print $6}'`
			fwpath=`echo $fwpath | sed -e 's/dvr\///g'`
			winpath="\\\\"
			winpath=${winpath}$(echo $fwpath | sed -e 's/\//\\\\/g')
			winpath=`echo $winpath | sed -e 's/release/project/g'`

			add_json_object_stringvalue "model" $model
			add_json_object_stringvalue "project_cp" $project_cp
			add_json_object_stringvalue "vendor" $vendor
			add_json_object_stringvalue "unit" $unit
			add_json_object_stringvalue "fwver" $fwver
			add_json_object_stringvalue "fwpath" $fwpath
			add_json_object_stringvalue "winpath" $winpath

			add_json_object_trail
		done < $clog

		add_json_array_trail

add_json_object_trail

