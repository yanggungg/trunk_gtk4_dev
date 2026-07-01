#!/bin/bash

CWD=$(pwd)
CONF_FILE=mk.conf
NETRA_CROSS=arm-none-linux-
HISIV200_CROSS=arm-hisiv200-linux-
HISIV200_CROSS_ALTER=arm-hisiv200-linux-gnueabi-
HISIV400_CROSS=arm-hisiv400-linux-
HISTBV310_CROSS=arm-histbv310-linux-
CA53_64BITS_CROSS=aarch64-ca53-linux-gnu-

. ./make.env

echo "TARGET_ROOT=$(cd $CWD/../.. && pwd)" > $CONF_FILE
echo "HOST_PATH=$(cd $CWD/.. && pwd)" >> $CONF_FILE
echo "WEBRA_PATH=$(cd $CWD && pwd)" >> $CONF_FILE

TARGET=netra

if [ $? != 0 ]; then
  echo "Cannot determine what is the target..."
  exit -1
fi

########################################
#for HISIV200 compiler header compatible
# ${HISIV200_CROSS}gcc -v

# if [ $? != 0 ]; then
#   echo "${HISIV200_CROSS}gcc is not exists, try alternative cc ${HISIV200_CROSS_ALTER}gcc"
#   ${HISIV200_CROSS_ALTER}gcc -v
#   if [ $? != 0 ]; then
#     echo "${HISIV200_CROSS_ALTER}gcc is not exists, no compiler for hisiv200"
#     exit -2
#   else
#     echo "use ${HISIV200_CROSS_ALTER}gcc as compiler for hisiv200"
#     HISIV200_CROSS=${HISIV200_CROSS_ALTER}
#   fi
# fi
########################################
echo "ksi_test"
echo $$TARGET_MODEL
########################################
# determine cross platform using model code
case $TARGET_MODEL in
  # *IPX*P3|*IPX*P3ECO|*IPXM*)
  #   TARGET=hisi
  #   echo "CROSS=$HISIV200_CROSS" >> $CONF_FILE
  #   echo "TARGET_BOARD=HISILLLICON" >> $CONF_FILE
  #   ;;
  # *IPX*P4|*IPX*L4|*IPX*P4E|_IPX_1648M4|_IPX_1648M4E)
  #   TARGET=hisi
  #   echo "CROSS=$HISIV400_CROSS" >> $CONF_FILE
  #   echo "TARGET_BOARD=HISILLLICON" >> $CONF_FILE
  #   ;;
  # *IPX*M4|*IPX*M4E)
  #   TARGET=hisi
  #   echo "CROSS=$HISTBV310_CROSS" >> $CONF_FILE
  #   echo "TARGET_BOARD=HISILLLICON" >> $CONF_FILE
  #   ;;
  # *IPX*VE3)
  #   TARGET=hisi
  #   echo "CROSS=$HISIV200_CROSS" >> $CONF_FILE
  #   echo "TARGET_BOARD=HISILLLICON" >> $CONF_FILE
  #   ;;
  # *IPX*|*SNF*|*HDI*|*HDY*|*NVS*)
  #   TARGET=netra
  #   echo "CROSS=$NETRA_CROSS" >> $CONF_FILE
  #   echo "TARGET_BOARD=NETRA" >> $CONF_FILE
  #   ;;
  # _ATM*H|_ANF*H|_UTM*D|*HDM*|*NCX*|*NMD*)
  #   TARGET=hisi
  #   echo "CROSS=$HISIV200_CROSS" >> $CONF_FILE
  #   echo "TARGET_BOARD=HISILICON" >> $CONF_FILE
  #   ;;
  # *INX*)
  #   #TODO
  #   TARGET=hisi
  #   echo "CROSS=$HISIV200_CROSS" >> $CONF_FILE
  #   echo "TARGET_BOARD=HISILICON" >> $CONF_FILE
  #   #TARGET=hisiv400
  #   #echo "CROSS=$HISIV400_CROSS" >> $CONF_FILE
  #   #echo "TARGET_BOARD=HISILICONV400" >> $CONF_FILE
  #   ;;
  *_IPX_32P5* | *_IPX_32M5*)
    TARGET=ca-64x
    echo "CROSS=$CA53_64BITS_CROSS" >> $CONF_FILE
    echo "TARGET_BOARD=NOVATEC" >> $CONF_FILE
    ;;
  *)
    echo "Cannot determine what is the target..."
    exit -1
    ;;
esac
########################################

########################################
# vendor specific
case $TARGET_VENDOR in
  *PELCO*)
    UITARGET=pelco
    echo "UITARGET=$UITARGET" >> $CONF_FILE
    ;;
  *)
    UITARGET=webra2
    echo "UITARGET=$UITARGET" >> $CONF_FILE
    ;;
esac
#######################################

echo "Make symlink for [$TARGET]"
rm -f nginx
ln -svf nginx-$TARGET nginx

echo "Make symlink for [$UITARGET]"
rm -f web/app
ln -svf app-$UITARGET web/app

pushd ./tools
rm -f debug
ln -sf debug-$TARGET debug
popd
