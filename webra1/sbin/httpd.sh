#!/bin/sh

WEBRA_PATH=/NFDVR/webra
WEBSERVER=$WEBRA_PATH/lighttpd/sbin/lighttpd
WEBCONF=$WEBRA_PATH/conf/lighttpd.conf
WEBLIB=$WEBRA_PATH/lighttpd/lib

. $WEBRA_PATH/sbin/functions.sh

httpd_start()
{
	$WEBSERVER -f $WEBCONF -m $WEBLIB

	if [ $? -eq 0 ]; then
		information "httpd is started"
	else
		warning "$0: can't start httpd"
	fi
}

httpd_stop()
{
	killall lighttpd

	if [ $? -eq 0 ]; then
		information "httpd is stopped"
	else
		warning "$0: can't stop httpd"
	fi
}

case "$1" in
	start)
	begin "Start Web Server"
	httpd_start
	end $?
	;;
	stop)
	begin "Stop Web Server"
	httpd_stop
	end $?
	;;
	reload)
	begin "Reload Web Server"
	httpd_stop

        if [ $? -eq 0 ]; then
	  httpd_start
	  end $?
        else
          error "$0; web server is not started"
        fi
	;;
	restart)
	begin "Restart Web Server"
	httpd_stop
	httpd_start
	end $?
	;;
	*)
	error "Usage: $0 (start|stop|restart)"
	;;
esac

is_nfs=$(cat /proc/cmdline | grep "/dev/nfs" | wc -l)

if [ $is_nfs -gt 0 ]
then
  echo "===RUNNING SOME NFS DEBUG FEATURES==="
  if [ -f ${WEBRA_PATH}/tools/debug/x11vnc ];
  then
    killall x11vnc
    ${WEBRA_PATH}/tools/debug/x11vnc -many -bg
  fi

fi

exit 0

