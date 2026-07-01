#!/bin/sh

TARGETPATH=/NFDVR/webra/lighttpd/sbin
WEBSERVER=$TARGETPATH/lighttpd
WEBCONF=$TARGETPATH/lighttpd.conf
WEBLIB=/NFDVR/webra/lighttpd/lib

. $TARGETPATH/functions.sh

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

exit 0
