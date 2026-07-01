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
echo "WEBRA_DIR=webra_ipx" >> $CONF_FILE

. ../make.env.model

TARGET=netra

if [ $? != 0 ]; then
  echo "Cannot determine what is the target..."
  echo "Make symlink for [NETRA]"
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
echo $TARGET_MODEL
case $TARGET_MODEL in
  # *IPX*P3|*IPX*P3ECO)
  #   TARGET=hisi
  #   echo "CROSS=$HISIV200_CROSS" >> $CONF_FILE
  #   echo "TARGET_BOARD=HISILLLICON" >> $CONF_FILE
  #   ;;
  # *IPX*P4|*IPX*L4|*IPX_1648M4)
  #   TARGET=hisi
  #   echo "CROSS=$HISIV400_CROSS" >> $CONF_FILE
  #   echo "TARGET_BOARD=HISILLLICON" >> $CONF_FILE
  #   ;;
  # *IPX*M4)
  #   TARGET=hisi
  #   echo "CROSS=$HISTBV310_CROSS" >> $CONF_FILE
  #   echo "TARGET_BOARD=HISILLLICON" >> $CONF_FILE
  #   ;;
  # *IPX*VE3)
  #   TARGET=hisi
  #   echo "CROSS=$HISIV200_CROSS" >> $CONF_FILE
  #   echo "TARGET_BOARD=HISILLLICON" >> $CONF_FILE
  #   ;;
  # *IPX*|*HDI*|*HDY*)
  #   TARGET=netra
  #   echo "CROSS=$NETRA_CROSS" >> $CONF_FILE
  #   echo "TARGET_BOARD=NETRA" >> $CONF_FILE
  #   ;;
  # _ATM_[0-9]*H*|_ANF_[0-9]*H*|_UTM*D|*HDM*)
  #   TARGET=hisi
  #   echo "CROSS=$HISIV200_CROSS" >> $CONF_FILE
  #   echo "TARGET_BOARD=HISILICON" >> $CONF_FILE
  #   ;;
  # _ANF4G_[0-9]*D*|_ATM4G_[0-9]*D*)
  #   TARGET=hisi
  #   echo "CROSS=$HISIV200_CROSS" >> $CONF_FILE
  #   echo "TARGET_BOARD=HISILICON" >> $CONF_FILE
  #   ;;
  *_IPX_32P5*| *_IPX_32M5*)
    TARGET=ca-64x
    echo "CROSS=$CA53_64BITS_CROSS" >> $CONF_FILE
    echo "TARGET_BOARD=NOVATEC" >> $CONF_FILE
    ;;
  *)
    TARGET=ca-64x
    echo "CROSS=$CA53_64BITS_CROSS" >> $CONF_FILE
    echo "TARGET_BOARD=NOVATEC" >> $CONF_FILE
esac

echo "Make symlink for [$TARGET] with model [${TARGET_MODEL}]"
rm -f lighttpd
ln -sf lighttpd-$TARGET lighttpd

pushd ./tools
ln -sf debug-$TARGET debug
popd

