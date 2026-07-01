#!/bin/sh

GRAY="\[\033[1;30m\]"
LIGHT_GRAY="\[\033[0;37m\]"
CYAN="\[\033[0;36m\]"
LIGHT_CYAN="\[\033[1;36m\]"
NO_COLOUR="\[\033[0m\]"

HTTP_PORT=-1
USE_SSL=
AUTH_METHOD=

err=0

if [ $# -eq 3 ];
then
  HTTP_PORT=$1
  USE_SSL=$2
  AUTH_METHOD=$3
else
  err=-10
fi

if [ $err -ge 0 -a $HTTP_PORT -lt 0 ];
then
  err=-1
fi

if [ $err -ge 0 ];
then
  case $USE_SSL in
    "enable")
      ;;
    "disable")
      ;;
    *)
      err=-2
      ;;
  esac
fi

if [ $err -ge 0 ];
then
  case $AUTH_METHOD in
    "basic")
      ;;
    "digest")
      ;;
    *)
      err=-3
      ;;
  esac
fi

if [ $err -lt 0 ];
then
  echo "$GRAY Invalid arguments ($err). Use Default Config $NO_COLOUR"
  HTTP_PORT=1004
  USE_SSL="disable"
  AUTH_METHOD="basic"
fi

echo "----port=$HTTP_PORT,use_ssl=$USE_SSL,AUTH_METHOD=$AUTH_METHOD----"

cwd=$(dirname $0)

OUTPUT=/NFDVR/onvif/lighttpd/sbin/lighttpd_onvif.conf
TMPL=/NFDVR/onvif/lighttpd/sbin/onvifinfo.conf.tmpl

echo "Web Info File $OUTPUT is made by template $TMPL"

sed -e "s/@HTTP_PORT@/$HTTP_PORT/" -e "s/@METHOD@/$AUTH_METHOD/" -e "s/@USESSL@/$USE_SSL/" $TMPL > $OUTPUT

