#!/bin/bash
 
NAME=$1
REALM=$2
PASS=$3

printf "%s:%s:%s\n" \
    "$NAME" \
    "$REALM" \
    $(printf "${NAME}:${REALM}:${PASS}" | openssl dgst -md5 | awk '{print $2}')
 
exit 0

