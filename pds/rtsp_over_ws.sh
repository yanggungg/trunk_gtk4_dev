#!/bin/sh

INFO="/tmp/rtsp_over_ws.info"
BINARY="/NFDVR/pds/rtsp_over_ws.bin"

while [ true ]
do
	if [ -f $INFO ]
	then
		$BINARY -i $INFO
		sleep 5
	else
		sleep 60
	fi
done
