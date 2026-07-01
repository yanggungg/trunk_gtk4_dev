#!/bin/sh

VERSION="/NFDVR/pds/version"
BINARY="/NFDVR/pds/pds"
VERSION_TMP="/NFDVR/pds/version.tmp"
BINARY_TMP="/NFDVR/pds/pds.tmp"

if [ -e $VERSION_TMP ] && [ -e $BINARY_TMP ]
then
	mv $VERSION_TMP -f $VERSION
	mv $BINARY_TMP -f $BINARY
fi

rm $VERSION_TMP
rm $BINARY_TMP

PDS_ENABLE="/tmp/pds_enable"
if [ -f $PDS_ENABLE ]
then
	$BINARY
else
	sleep 60
fi
