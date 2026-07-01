#!/bin/sh

YEAR=`date +%Y`
MON=`date +%m`
DAY=`date +%d`
HOUR=`date +%H`
MIN=`date +%M`
SEC=`date +%S`

echo "CACHE MANIFEST" > webra.appcache;
echo "" >> webra.appcache;

echo "# Version : "${YEAR}"."${MON}"."${DAY}" "${HOUR}":"${MIN}":"${SEC} >> webra.appcache;

echo "" >> webra.appcache;
echo "CACHE:" >> webra.appcache;

for loopdirectory in ` find ./htdocs/img -type f -print`; do
  echo $loopdirectory >> webra.appcache;
done 

# for loopdirectory in ` find ./htdocs/views -type f -print`; do
#   echo $loopdirectory >> webra.appcache;
# done 

for loopdirectory in ` find ./htdocs/styles -type f -print`; do
  echo $loopdirectory >> webra.appcache;
done 

for loopdirectory in ` find ./htdocs/images -type f -print`; do
  echo $loopdirectory >> webra.appcache;
done 

for loopdirectory in ` find ./htdocs/components -type f -print`; do
  echo $loopdirectory >> webra.appcache;
done 

echo "" >> webra.appcache;
echo "NETWORK:" >> webra.appcache;
echo "*" >> webra.appcache;



sed -i 's/\.\/htdocs\//\//g' webra.appcache