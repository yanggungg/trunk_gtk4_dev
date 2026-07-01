#!/bin/sh

ZABBIX_SERVICE="zabbix-agent"
CHECK_INTERVAL=120

echo "Zabbix Agent watchdog start"

while true; do

        if ps -ef | grep -v grep | grep -q zabbix_agentd; then
           :  
        else
            /NFDVR/data/zabbix/zabbix_agentd
        fi

    sleep $CHECK_INTERVAL
done


