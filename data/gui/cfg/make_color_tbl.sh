#!/bin/bash

if [ $# -ne 2 ]; then
	echo "Usage : make_color_tbl.sh <txt file> <vendor code>"
	echo ""
	echo "    ex) make_color_tbl.sh cbc.txt 32"
	exit 1
fi 

if [ -f ./color.cfg.$2 ];
	then
	if [ -f ./color.cfg.$2.pre ];
		then
			rm color.cfg.$2.pre
	fi

	cp color.cfg.$2 color.cfg.$2.pre
fi

echo '<color_file>'		> color.cfg.$2
echo '<header>'			>> color.cfg.$2
echo '<item key="header.ui_type"			type="STRING" 	min="0" max="8" val="'$2'" />' 		>> color.cfg.$2
echo '<item key="header.ver"				type="STRING" 	min="0" max="9999" val="123" />' 	>> color.cfg.$2
echo '<item key="color.cnt"					type="STRING" 	min="0" max="9999" val="1200" />' 	>> color.cfg.$2
echo '</header>'		>> color.cfg.$2
echo 					>> color.cfg.$2

echo '<color_value>'	>> color.cfg.$2

POST_IDX=0

while read COLOR_IDX COLOR_VAL
do
	if [ $COLOR_IDX -ne $POST_IDX ]
	then
		echo "wrong index number. $COLOR_IDX > $POST_IDX".
	fi	

	POST_IDX=`expr $POST_IDX + 1`

	echo -n '<item key="color.' 		>> color.cfg.$2
	echo -n "${COLOR_IDX}" 				>> color.cfg.$2
	echo -n '"				type="STRING"   min="0" max="32" val="' 	>> color.cfg.$2

	COLOR=${COLOR_VAL:1:6}
	SIZE=`echo ${#COLOR}`

	if [ $SIZE -eq 6 ]
	then
		echo -n "${COLOR}" 		>> color.cfg.$2
	else
		echo -n "0" 			>> color.cfg.$2
	fi

	echo '" />' 				>> color.cfg.$2	
done<$1

echo '</color_value>' >> color.cfg.$2
echo '</color_file>' >> color.cfg.$2

diff color.cfg.$2.pre color.cfg.$2
