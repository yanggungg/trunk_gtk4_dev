#!/bin/sh

echo "update usr/local/lib"
#ls -la ../usr/local/lib

rm -f ../usr/local/lib/gstreamer-0.10/libgstnfbuddy.a
rm -f ../usr/local/lib/gstreamer-0.10/libgstnfbuddy.la
rm -f ../usr/local/lib/gstreamer-0.10/libgstnflistbuffer.a
rm -f ../usr/local/lib/gstreamer-0.10/libgstnflistbuffer.la

cp -f lib/nmf/lib/usr/local/lib/libgstnfbuddy.so                  ../usr/local/lib/
cp -f lib/nmf/lib/usr/local/lib/libgstnflistbuffer.so             ../usr/local/lib/

ls -la ../usr/local/lib


echo "update usr/local/lib/gstreamer-0.10"
#ls -la ../usr/local/lib/gstreamer-0.10/

rm -f ../usr/local/lib/gstreamer-0.10/*.la
rm -f ../usr/local/lib/gstreamer-0.10/*.a

cp -f lib/nmf/lib/usr/local/lib/gstreamer-0.10/libgstmrtpsrc.so   ../usr/local/lib/gstreamer-0.10/
cp -f lib/nmf/lib/usr/local/lib/gstreamer-0.10/libgstnfapp.so     ../usr/local/lib/gstreamer-0.10/
cp -f lib/nmf/lib/usr/local/lib/gstreamer-0.10/libgstnfsstsrc.so  ../usr/local/lib/gstreamer-0.10/

ls -la ../usr/local/lib/gstreamer-0.10/

echo "update /usr/local/include/gstreamer-0.10/gst/nf/"
cp -f lib/nmf/lib/usr/local/include/gstreamer-0.10/gst/nf/*.h     ../usr/local/include/gstreamer-0.10/gst/nf/
ls -la ../usr/local/include/gstreamer-0.10/gst/nf/


echo "done!!"
echo "done!!"


