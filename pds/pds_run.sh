#!/bin/sh

VERSION="/NFDVR/pds/version"
BINARY="/NFDVR/pds/pds.bin"
VERSION_TMP="/NFDVR/pds/version.tmp"
BINARY_TMP="/NFDVR/pds/pds.tmp"
PDS_ENABLE="/tmp/pds_enable"

CURR_T=$(date +%s)
LAST_T=$(date +%s)
SLEEP_T=0
RANDOM=$$
STEP_NUM=1

get_sleep_time()
{
	DIFF_T=$((LAST_T - CURR_T))

	if [ $DIFF_T -lt 0 ]
	then
		SLEEP_T=0
	elif [ $DIFF_T -gt 60 ]
	then
		STEP_NUM=1
		SLEEP_T=$((10 + RANDOM % 10))
	else
		STEP_NUM=$((STEP_NUM+1))
		SLEEP_T=$((STEP_NUM * (STEP_NUM-1) * 30 + RANDOM % 20))
		
		if [ $SLEEP_T -gt 7200 ]
		then
			SLEEP_T=$((7200 + RANDOM % 20))
		fi
	fi
}

while [ true ]
do
	if [ -e $VERSION_TMP ] && [ -e $BINARY_TMP ]
	then
		mv $VERSION_TMP -f $VERSION
		mv $BINARY_TMP -f $BINARY
	fi

	rm $VERSION_TMP
	rm $BINARY_TMP

	if [ -f $PDS_ENABLE ]
	then
		CURR_T=$(date +%s)
		$BINARY
		LAST_T=$(date +%s)
		
		get_sleep_time
		sleep $SLEEP_T
	else
		STEP_NUM=1
		sleep 10
	fi
done
