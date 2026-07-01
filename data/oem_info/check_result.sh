#!/bin/sh

rm -rf tmp/*

chmod 755 result/*.log

for list in `find ./result/*.log`
do
	sh $list
done

