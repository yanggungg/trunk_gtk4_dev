#!/bin/sh
curr_time=`date +%H%M%S`
curr_day=`date +%Y%m%d`

TARGET_HOME=$(cd ${0%/*} && echo $PWD)
INFO=`svn info $TARGET_HOME`

RELEASE_TARGET="http://192.168.200.250/svn/dvr/webra/release"

SOURCE=`echo "$INFO" | awk '{ split($0,arr,"URL: http"); printf("%s",arr[2]);}'`
SOURCE="http$SOURCE"

MODEL=$1
VERSION=$2

if [ "$1" == "" ]
then
  echo "!!!!!!!! SVN Release Error(MODEL==null)!!!!!!!!"
  exit -1
fi

if [ "$2" == "" ]
then
  echo "!!!!!!!! SVN Release Error(VERSION==null)!!!!!!!!"
  exit -1
fi
echo "!!!!!!!! SVN Release START !!!!!!!!"
echo "==========================================================="
echo "COPY SOURCE : $SOURCE"
echo "MODEL : $MODEL"
echo "VERSION : $VERSION"
echo "RELEASE DATE : $curr_day/$curr_time"
echo "RELEASE SOURCE : $SOURCE" 
echo "RELEASE TARGET : $RELEASE_TARGET/$MODEL-$VERSION-$curr_day-$curr_time"
echo "==========================================================="

svn copy "$SOURCE" "$RELEASE_TARGET/$MODEL-$VERSION-$curr_day-$curr_time" -m "[RELEASE SOURCE : $SOURCE] [RELEASE TARGET : $RELEASE_TARGET/$MODEL-$VERSION-$curr_day-$curr_time]"
# svn switch "$RELEASE_TARGET/$MODEL-$VERSION-$curr_day-$curr_time"

echo "!!!!!!!! SVN Release END !!!!!!!!"