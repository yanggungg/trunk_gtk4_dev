#!/bin/sh

CWD=$(dirname $0)

init() {
  PIDLIST=""
  PIDS=""

  if [ ! $PID_PATH ]
  then
    PID_PATH=/tmp/webra
  fi

  PIDFILES=$(ls ${PID_PATH}/*.pid)

  for pidfile in ${PIDFILES}
  do
    pid=$(cat ${pidfile} | tr '\n' ' ')
    PIDLIST=${PIDLIST}${pidfile}:${pid}" "
    PIDS="${PIDS} ${pid}"
  done

  echo "watching pids... ${PIDLIST}"
}

init

while true; do
  for pid in ${PIDS}
  do
    if [ ! -e /proc/${pid} ]
    then
      echo "[WEBRA CGI] ERROR ${pid} is killed!!"
      echo "[WEBRA CGI] restart web server"
      ${CWD}/httpd.sh restart
      exit 0
    fi
  done
  sleep 5
done

