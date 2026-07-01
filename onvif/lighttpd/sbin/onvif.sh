#!/bin/sh

TARGETPATH=/NFDVR/onvif/lighttpd/sbin

WEBSERVER=$TARGETPATH/lighttpd
WEBCONF=$TARGETPATH/lighttpd_onvif.conf
WEBLIB=$TARGETPATH/../lib

. $TARGETPATH/functions.sh

onvif_start()
{
  $WEBSERVER -f $WEBCONF -m $WEBLIB

  if [ $? = 0 ]; then
    information "httpd is started with "$WEBCONF
  else
    warning "$0: can't start httpd"
  fi
}

onvif_stop()
{
  killall -9 lighttpd
  ps |grep /NFDVR/onvif/lighttpd/sbin/lighttpd|grep -v grep|awk '{print "kill -TERM "$2}' | sh -x
  for pid in $(ps -ef | grep '/NFDVR/onvif/lighttpd/htdocs/cgi-bin/' | grep -v grep | awk '{print $2}')
    do
      kill -9 "$pid"
    done
  if [ $? = 0 ]; then
    information "httpd is stopped"
  else
    warning "$0: can't stop httpd"
  fi
}

case "$1" in
  start)
    begin "Start Onvif http Server"
    onvif_start
    end $?
    ;;
  stop)
    begin "Stop Onvif http Server"
    onvif_stop
    end $?
    ;;
  restart)
    begin "Restart Onvif http Server"
    onvif_stop
    onvif_start
    end $?
    ;;
  *)
    error "Usage: $0 (start|stop|restart)"
    ;;
esac

exit 0

