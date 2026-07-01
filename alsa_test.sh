#! /bin/sh
MODEL_TYPE=`awk '/TARGET_MODEL/{ print substr($0, length("TARGET_MODEL=")+1) }' ./make.env.model`
is_aType=$(cat /proc/cmdline | grep "a_type" | wc -l)

if [ $MODEL_TYPE = '_IPX_0824M4' ] || [ $MODEL_TYPE = '_IPX_0412M4' ]
then
	if [ $is_aType = 1 ]
	then
	amixer -c 2 sset 'PCM',0 100% 100% on
		if [ $? -eq 0 ];then
		echo "[amixer -c 2 sset 'PCM',0 100% 100%] on OK!"
		else
		echo "[amixer -c 2 sset 'PCM',0 100% 100%] on Failure!"
		fi
		amixer -c 2 sset 'Mic',0 50%
		if [ $? -eq 0 ];then
		echo "[amixer -c 2 sset 'Mic',0 50%] on OK!"
		else
		echo "[amixer -c 2 sset 'Mic',0 50%] on Failure!"
		fi
		amixer -c 2 sset 'Auto Gain Control',0 off
		if [ $? -eq 0 ];then
		echo "[amixer -c 2 sset 'Auto Gain Control',0 off] on OK!"
		else
		echo "[amixer -c 2 sset 'Auto Gain Control',0 off] on Failure!"
		fi
	fi
fi