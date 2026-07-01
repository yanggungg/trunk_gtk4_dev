#!/bin/bash

CWD=$(pwd)
#WEBRA2LIBS=$(cd $CWD/../../lib/jansson-linux/lib && pwd)
WEBRA2LIBS=$(pwd)/lib

export LD_LIBRARY_PATH=$WEBRA2LIBS
./api_doc

