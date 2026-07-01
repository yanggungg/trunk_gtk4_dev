#!/bin/sh

. $(dirname $0)/functions.sh

CWD=$(dirname $0)
NGINX_PATH=/NFDVR/webra/nginx
FCGI_PATH=/NFDVR/webra/cgi-bin
CONF_TMPL_PATH=/NFDVR/webra/conf
CONF_PATH=/tmp/webra/conf
NGINX_CONF=${CONF_PATH}/nginx.conf
HTTP_PORT_CONF=${CONF_PATH}/http_port.conf.inc
MAKE_HTTPS_PORT_CONF=/NFDVR/webra/conf/make_https_port_conf.sh
HTTPS_PORT_CONF=${CONF_PATH}/https_port.conf.inc
HTTP_PORT_IPv6_CONF=${CONF_PATH}/http_port_ipv6.conf.inc
HTTPS_PORT_IPv6_CONF=${CONF_PATH}/https_port_ipv6.conf.inc
HTTP_AUTH_METHOD_CONF=${CONF_PATH}/http_auth_method.conf.inc
HTTPSRV=/tmp/webra/.httppsrv
ONVIF_CONF=${CONF_PATH}/onvif.conf.inc
ZLOGCONF=${CONF_PATH}/zlog.conf
ZLOGCONF2=${CONF_PATH}/zlog-client.conf
RTSP_OVER_HTTP_CONF_DEFAULT=${CONF_PATH}/rtsp_over_http.default
RTSP_OVER_HTTP_CONF_GNZMEDIA=${CONF_PATH}/rtsp_over_http.gnz_media
RTSP_OVER_HTTP_CONF_RVI=${CONF_PATH}/rtsp_over_http.rvi

unspawn_fcgi() {
  PIDFILE=$(find /tmp/webra -name "*.fcgi.pid")

  for pid in $PIDFILE
  do
    information "kill $pid"
    kill $(cat $pid)
  done

  rm -f $PIDFIILE

  information "unspawning fcgis end"
}

_spawn_fcgi_each() {
  NAME=$1
  SOCKET=$2
  CHILD=$3
  information "spawning fcgi $NAME using $SOCKET"
  ${NGINX_PATH}/bin/spawn-fcgi -P /tmp/webra/$NAME.pid -d ${FCGI_PATH} -F $CHILD -s $SOCKET ${FCGI_PATH}/$NAME
}

spawn_fcgi() {
  #_spawn_fcgi_each auth.fcgi /tmp/webra/uds-auth 1
  #_spawn_fcgi_each session.fcgi /tmp/webra/uds-sess 1
  _spawn_fcgi_each webra.fcgi /tmp/webra/uds2 2
  _spawn_fcgi_each jpeg.fcgi /tmp/webra/uds-jpeg 3
  #_spawn_fcgi_each upload.fcgi /tmp/webra/uds-upload 1
  _spawn_fcgi_each webra_fcgi.fcgi /tmp/webra/udsold 1
}

zlog_conf_chk() {
  if [ -f ${ZLOGCONF} ];
  then
    ${NGINX_PATH}/bin/zlog-chk-conf ${ZLOGCONF}
    if [ $? != 0 ];
    then
      warning "zlog_conf is not valid"
    fi
  fi

  if [ -f ${ZLOGCONF2} ];
  then
    ${NGINX_PATH}/bin/zlog-chk-conf ${ZLOGCONF2}
    if [ $? != 0 ];
    then
      warning "zlog_conf is not valid"
    fi
  fi
}

make_conf() {
  information "Making NGINX CONF FILE"
  echo "cp -a ${CONF_TMPL_PATH} ${CONF_PATH}"
  rm -rf ${CONF_PATH} 2> /dev/null
  cp -a ${CONF_TMPL_PATH} ${CONF_PATH}
  sh ${MAKE_HTTPS_PORT_CONF}
  # zlog_conf_chk

  if [ -f ${HTTPSRV} ];
  then
    . ${HTTPSRV}
  else
    HTTP_LISTEN_PORT=80
    warning "NO SERVER setting, LISTEN ON 80 PORT only"
  fi

  case $HTTP_USE_SSL in
    "ssl_only")
      information "USE SSL ONLY ${HTTP_LISTEN_PORT_SSL} ${HTTP_USE_IPv6}"
      sed -i "s|listen[ ]\+[0-9]\+|listen ${HTTP_LISTEN_PORT_SSL} ssl|g" ${HTTPS_PORT_CONF}
      sed -i "s|##INCLUDE FOR HTTPS CONFIG INCLUDE|include ${HTTPS_PORT_CONF};|g" ${NGINX_CONF}
      sed -i "s/http:\/\/127.0.0.1:1004/https:\/\/127.0.0.1:1004/g" ${NGINX_CONF}
      sed -i "s/http:\/\/127.0.0.1:702/https:\/\/127.0.0.1:702/g" ${NGINX_CONF}

      if [ ${HTTP_USE_IPv6} = 0 ]; then
        sed -i "s|include ${HTTPS_PORT_IPv6_CONF};|##INCLUDE FOR HTTPS IPV6 CONFIG INCLUDE|g" ${NGINX_CONF}
      else
        sed -i "s|\[::\]:\+[0-9]\+|[::]:${HTTP_LISTEN_PORT_SSL} ssl|g" ${HTTPS_PORT_IPv6_CONF}
        sed -i "s|##INCLUDE FOR HTTPS IPV6 CONFIG INCLUDE|include ${HTTPS_PORT_IPv6_CONF};|g" ${NGINX_CONF}
      fi
      ;;
    "http_ssl")
      information "USE HTTP + SSL on ${HTTP_LISTEN_PORT} ${HTTP_LISTEN_PORT_SSL} ${HTTP_USE_IPv6}"
      sed -i "s/http:\/\/127.0.0.1:1004/https:\/\/127.0.0.1:1004/g" ${NGINX_CONF}
      sed -i "s/http:\/\/127.0.0.1:702/https:\/\/127.0.0.1:702/g" ${NGINX_CONF}
      sed -i "s|listen[ ]\+[0-9]\+|listen ${HTTP_LISTEN_PORT}|g" ${HTTP_PORT_CONF}
      sed -i "s|##INCLUDE FOR HTTP CONFIG INCLUDE|include ${HTTP_PORT_CONF};|g" ${NGINX_CONF}
      sed -i "s|listen[ ]\+[0-9]\+|listen ${HTTP_LISTEN_PORT_SSL} ssl|g" ${HTTPS_PORT_CONF}
      sed -i "s|##INCLUDE FOR HTTPS CONFIG INCLUDE|include ${HTTPS_PORT_CONF};|g" ${NGINX_CONF}

      if [ ${HTTP_USE_IPv6} = 0 ]; then
        sed -i "s|include ${HTTP_PORT_IPv6_CONF}|##INCLUDE FOR HTTP CONFIG IPV6 INCLUDE;|g" ${NGINX_CONF}
        sed -i "s|include ${HTTPS_PORT_IPv6_CONF}|##INCLUDE FOR HTTPS CONFIG IPV6 INCLUDE;|g" ${NGINX_CONF}
      else
        sed -i "s|\[::\]:\+[0-9]\+|[::]:${HTTP_LISTEN_PORT}|g" ${HTTP_PORT_IPv6_CONF}
        sed -i "s|\[::\]:\+[0-9]\+|[::]:${HTTP_LISTEN_PORT_SSL} ssl|g" ${HTTPS_PORT_IPv6_CONF}
        sed -i "s|##INCLUDE FOR HTTP CONFIG IPV6 INCLUDE|include ${HTTP_PORT_IPv6_CONF};|g" ${NGINX_CONF}
        sed -i "s|##INCLUDE FOR HTTPS CONFIG IPV6 INCLUDE|include ${HTTPS_PORT_IPv6_CONF};|g" ${NGINX_CONF}
      fi
      ;;
    * | "http_only")
      information "USE HTTP ONLY ${HTTP_LISTEN_PORT} ${HTTP_USE_IPv6}"
      sed -i "s/https:\/\/127.0.0.1:1004/http:\/\/127.0.0.1:1004/g" ${NGINX_CONF}
      sed -i "s/https:\/\/127.0.0.1:702/http:\/\/127.0.0.1:702/g" ${NGINX_CONF}
      sed -i "s|listen[ ]\+[0-9]\+|listen ${HTTP_LISTEN_PORT}|g" ${HTTP_PORT_CONF}
      sed -i "s|##INCLUDE FOR HTTP CONFIG INCLUDE|include ${HTTP_PORT_CONF};|g" ${NGINX_CONF}

      if [ ${HTTP_USE_IPv6} = 0 ]; then
        sed -i "s|include ${HTTP_PORT_IPv6_CONF}|##INCLUDE FOR HTTP CONFIG IPV6 INCLUDE;|g" ${NGINX_CONF}
      else
        sed -i "s|\[::\]:\+[0-9]\+|[::]:${HTTP_LISTEN_PORT}|g" ${HTTP_PORT_IPv6_CONF}
        sed -i "s|##INCLUDE FOR HTTP CONFIG IPV6 INCLUDE|include ${HTTP_PORT_IPv6_CONF};|g" ${NGINX_CONF}
      fi
      ;;
  esac

  case $INITIALIZED in
		"1")
			information "INITIALIZED"
			sed -i "s|##INCLUDE ONVIF CONF AFTER SETTING PASSWORD|include ${ONVIF_CONF};|g" ${NGINX_CONF}
			;;
		*)
			information "NOT INITIALIZED"
			;;
	esac

  case $VENDOR in
    "CBC" | "ENE")
      sed -i "s|include ${RTSP_OVER_HTTP_CONF_DEFAULT};|##INCLUDE FOR HTTP OVER RTSP DEFAULT|g" ${NGINX_CONF}
      sed -i "s|include ${RTSP_OVER_HTTP_CONF_RVI};|##INCLUDE FOR HTTP OVER RTSP RVI|g" ${NGINX_CONF}
      sed -i "s|##INCLUDE FOR HTTP OVER RTSP GNZ_MEDIA|include ${RTSP_OVER_HTTP_CONF_GNZMEDIA};|g" ${NGINX_CONF}
      ;;
    "RVI")
      sed -i "s|include ${RTSP_OVER_HTTP_CONF_DEFAULT};|##INCLUDE FOR HTTP OVER RTSP DEFAULT|g" ${NGINX_CONF}
      sed -i "s|include ${RTSP_OVER_HTTP_CONF_GNZMEDIA};|##INCLUDE FOR HTTP OVER RTSP GNZ_MEDIA|g" ${NGINX_CONF}
      sed -i "s|##INCLUDE FOR HTTP OVER RTSP RVI|include ${RTSP_OVER_HTTP_CONF_RVI};|g" ${NGINX_CONF}
      ;;
    *)
      sed -i "s|include ${RTSP_OVER_HTTP_CONF_GNZMEDIA};|##INCLUDE FOR HTTP OVER RTSP GNZ_MEDIA|g" ${NGINX_CONF}
      sed -i "s|include ${RTSP_OVER_HTTP_CONF_RVI};|##INCLUDE FOR HTTP OVER RTSP RVI|g" ${NGINX_CONF}
      sed -i "s|##INCLUDE FOR HTTP OVER RTSP DEFAULT|include ${RTSP_OVER_HTTP_CONF_DEFAULT};|g" ${NGINX_CONF}
      ;;
  esac

  case $HTTP_AUTH_METHOD in
    "digest")
      information "USE HTTP DIGEST"
      sed -i "s|auth_basic|auth_digest|g" ${HTTP_AUTH_METHOD_CONF}
      ;;
    * | "basic")
      information "USE HTTP BASIC"
      sed -i "s|auth_digest|auth_basic|g" ${HTTP_AUTH_METHOD_CONF}
      ;;
  esac
}

nginx_start()
{
  ${NGINX_PATH}/sbin/nginx -c ${NGINX_CONF}

  if [ $? = 0 ] ; then
    information "fcgi started"
  else
    warning "$0: fcgi not started"
    end $?
  fi

  if [ $? = 0 ] ; then
    information "nginx started"
  else
    warning "$0: nginx not started"
  fi

  rm "/tmp/webra/error_log"
}

nginx_reload()
{
  ${NGINX_PATH}/sbin/nginx -s reload

  if [ $? = 0 ] ; then
    information "nginx reloaded"
  else
    warning "$0: nginx not reloaded"
  fi

  rm "/tmp/webra/error_log"
}

nginx_stop()
{
  #${NGINX_PATH}/sbin/nginx -s quit
  ${NGINX_PATH}/sbin/nginx -s stop

  if [ $? = 0 ]; then
      information "nginx is stopped"
  else
      warning "$0: can't stop nginx"
  fi

  rm "/tmp/webra/error_log"
}

is_nfs=$(cat /proc/cmdline | grep "/dev/nfs" | wc -l)

debug_start()
{
    if [ $is_nfs -gt 0 ]
    then
        echo "===RUNNING SOME NFS DEBUG FEATURES==="
        if [ -f ${CWD}/../tools/debug/x11vnc ];
        then
            killall x11vnc
            ${CWD}/../tools/debug/x11vnc -many -bg
        fi

    fi
}

case "$1" in
  start)
    begin "Start Web Server"
    mkdir /tmp/webra 2> /dev/null
    make_conf

    spawn_fcgi
    nginx_start
    debug_start
    end $?
    ;;
  stop)
    begin "Stop Web Server"
    unspawn_fcgi
    nginx_stop
    end $?
    ;;
  restart)
    begin "Restart Web Server"
    mkdir /tmp/webra 2> /dev/null
    make_conf

    unspawn_fcgi
    nginx_stop

    sleep 1

    spawn_fcgi
    nginx_start
    end $?
    ;;
  reload)
    begin "Reload Web Server"
    mkdir /tmp/webra 2> /dev/null
    make_conf

    nginx_reload
    end $?
    ;;
  zlog)
    begin "zlog conf check"
    zlog_conf_chk
    ;;
  *)
    error "Usage: $0 (start|stop|restart|reload)"
    ;;
esac

exit 0

