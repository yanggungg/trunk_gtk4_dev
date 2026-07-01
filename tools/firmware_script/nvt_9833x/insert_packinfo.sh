#! /bin/bash

jsfile="packaging.json"
msg=`curl -s -X POST -H "Accept: application/json" -H "Content-Type: application/json" -d "@$jsfile" http://192.168.200.5/rose/insert_packinfo2.php`
echo $msg
