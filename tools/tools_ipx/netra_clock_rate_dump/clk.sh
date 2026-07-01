#!/bin/sh
#  Clock tree browser
#  Version: 1.0
#  Copyright (C) {2011} Texas Instruments Incorporated - http://www.ti.com/
#
#  USAGE
#     $ browser [attribute] [clock]
#     attribute - can be either rate; flags or usecount
#   clock - clock source to browse; optional parameter; if not specified
#           displays the specified attribute for all the clocks in system 
#  EXAMPLES
#     $browser rate dpll1_fck # Display rate for dpll1_fck
#     $browser rate dpll1 # Display rate for all clocks associated with dpll1
#  ASSUMPTIONS
#     Assumes debug filesystem is available and mounted at /sys/kernel/debug
cd /sys/kernel/debug/clock/
if [ "$2" != "" ]
then find ./ -type f -name $1 | grep $2 > /var/myfile;
else find ./ -type f -name $1 > /var/myfile;
fi
while read line
do
	echo "$line ==> `cat $line`";
done < "/var/myfile"

