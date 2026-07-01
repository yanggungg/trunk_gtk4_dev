#!/bin/sh

echo "##########################################################################"
echo "## make links for webra."
echo "##########################################################################"

MODEL=$1
VENDOR=$2

if [ "$1" == "" ]
then
  MODEL=IPX
fi

if [ "$2" == "" ]
then
  VENDOR=ITX
fi

echo "Build for"
echo "MODEL:$MODEL"
echo "VENDOR:$VENDOR"
PWD=`dirname $0`
HTDOCS=$PWD/htdocs

echo "[$0] pwd=$PWD HTDOCS=$HTDOCS VENDOR=$VENDOR"

WEBRA_LANG_PATH=$HTDOCS/language
WEBRA_STYLE_PATH=$HTDOCS/styles/styles
WEBRA_IMAGE_PATH=$HTDOCS/images/images
WEBRA_ACTIVEX_PATH=$HTDOCS/activex/WebViewer.exe
WEBRA_ACTIVEX_EXE_PATH=$HTDOCS/activex/WebViewer.exe
#WEBRA_ACTIVEX_TRUSTSITE_PATH=$HTDOCS/activex/regtrustsite.cab
WEBRA_LOGO_IMAGE_PATH=$HTDOCS/images/images/logo.gif
WEBRA_401_PAGE=$HTDOCS/error/status-401.html

rm -v $WEBRA_401_PAGE
rm -v $WEBRA_STYLE_PATH
rm -v $WEBRA_LOGO_IMAGE_PATH
rm -v $WEBRA_IMAGE_PATH
rm -v $WEBRA_ACTIVEX_PATH
rm -v $WEBRA_ACTIVEX_EXE_PATH
rm -v $WEBRA_ACTIVEX_TRUSTSITE_PATH

TARGET_WEBRA_STYLES=styles_itx
TARGET_WEBRA_IMAGES=images_itx
TARGET_WEBRA_ACTIVEX=activex/WebViewer_ITX.exe
#TARGET_WEBRA_ACTIVEX_TRUSTSITE=regtrustsite/regtrustsite_ITX.cab

#LOGO_PATH=../logo #for link
LOGO_PATH=$HTDOCS/images/logo #for copy
TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_default.gif

TARGET_401_PAGE=status-401-normal.html

case "$VENDOR" in
  "NOVUS")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_novus.gif
  TARGET_WEBRA_ACTIVEX=activex/WebViewer_novus.exe
    TARGET_WEBRA_ACTIVEX_EXE=activex/WebViewer_novus.exe
  #TARGET_WEBRA_ACTIVEX_TRUSTSITE=regtrustsite/regtrustsite_novus.cab
  ;;
  "LOGICOM")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_logicom.gif
  ;;
  "ASP")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_asp.gif
  TARGET_WEBRA_ACTIVEX=activex/WebViewer_asp.exe
  TARGET_WEBRA_ACTIVEX_EXE=activex/WebViewer_asp.exe
  #TARGET_WEBRA_ACTIVEX_TRUSTSITE=regtrustsite/regtrustsite_asp.cab
  ;;
  "DIGIMERGE")
  TARGET_WEBRA_ACTIVEX=activex/WebViewer_DIGIMERGE.exe
  TARGET_WEBRA_ACTIVEX_EXE=activex/WebViewer_DIGIMERGE.exe
  #TARGET_WEBRA_ACTIVEX_TRUSTSITE=regtrustsite/regtrustsite_digimerge.cab
  ;;
  "CBC")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_cbc.gif
  TARGET_WEBRA_ACTIVEX=activex/WebViewer_CBC.exe
  TARGET_WEBRA_ACTIVEX_EXE=activex/WebViewer_CBC.exe
  #TARGET_WEBRA_ACTIVEX_TRUSTSITE=regtrustsite/regtrustsite_cbc.cab
  ;;
  "DAYOU")
  TARGET_WEBRA_ACTIVEX=activex/WebViewer_Dayou.exe
  TARGET_WEBRA_ACTIVEX_EXE=activex/WebViewer_Dayou.exe
  ;;
  "MACE")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_mace.gif
  ;;
  "HONEYWELL")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_honeywell.gif
  ;;
  "VICON")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_vicon.gif
  ;;
  "GPS")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_gps.gif
  ;;
  "QVS")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_qvs.gif
  ;;
  "SUNSTATE")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_sunstate.gif
  ;;
  "I3DVR")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_i3dvr.gif
  ;;
  "KOBI")
    if [[ $MODEL =~ 'IPX' ]];
    then
      TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_kobi_easyip.gif
    else
      TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_kobi.gif
    fi
  ;;
  "VITEK")
  TARGET_WEBRA_ACTIVEX=activex/WebViewer_vitek.exe
  TARGET_WEBRA_ACTIVEX_EXE=activex/WebViewer_vitek.exe
  #TARGET_WEBRA_ACTIVEX_TRUSTSITE=regtrustsite/regtrustsite_vitek.cab
    if [[ $MODEL =~ 'ANF' ]];
    then 
      TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_vitek.gif        
    fi
    if [[ $MODEL =~ 'ATM' ]];
    then 
      TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_vitek.gif        
    fi
    if [[ $MODEL =~ 'UTM' ]];
    then 
      TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_vitek.gif        
    fi
  ;;
  "VIDECON")
    if [[ $MODEL =~ 'IPX' ]];
    then
      TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_videcon_hdip.gif
    fi
  ;;
  "ORION")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_orion.gif
  ;;
  "G4S")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_g4s.gif
  ;;
  "AMBUSH")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_ambush.gif
  ;;
  "CSI")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_csi.gif
  ;;
  "QVS_RED")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_qvsred.gif
  ;;
  "KMW")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_kmw.gif
  ;;
  "S1")
  TARGET_401_PAGE=status-401-s1.html
  # 언어 파일 삭제 하는 땜빵코드임.
  rm -rf $WEBRA_LANG_PATH/brazil*
  rm -rf $WEBRA_LANG_PATH/bulgarian*
  rm -rf $WEBRA_LANG_PATH/chinese*
  rm -rf $WEBRA_LANG_PATH/czech*
  rm -rf $WEBRA_LANG_PATH/danish*
  rm -rf $WEBRA_LANG_PATH/dutch*
  rm -rf $WEBRA_LANG_PATH/finnish*
  rm -rf $WEBRA_LANG_PATH/french*
  rm -rf $WEBRA_LANG_PATH/german*
  rm -rf $WEBRA_LANG_PATH/greek*
  rm -rf $WEBRA_LANG_PATH/italian*
  rm -rf $WEBRA_LANG_PATH/persian*
  rm -rf $WEBRA_LANG_PATH/polish*
  rm -rf $WEBRA_LANG_PATH/portuguese*
  rm -rf $WEBRA_LANG_PATH/russian*
  rm -rf $WEBRA_LANG_PATH/spanish*
  rm -rf $WEBRA_LANG_PATH/swedish*
  rm -rf $WEBRA_LANG_PATH/thai*
  rm -rf $WEBRA_LANG_PATH/turkish*
  ;;
  *)
  ;;
esac

ln -svf $TARGET_WEBRA_STYLES $WEBRA_STYLE_PATH
ln -svf $TARGET_WEBRA_IMAGES $WEBRA_IMAGE_PATH

FORTEST=htdocs/activex/$TARGET_WEBRA_ACTIVEX
if [ ! -f $FORTEST ]; then

	echo "!!!!!!!!TARGET WEBRA ACTIVEX FILE $TARGET_WEBRA_ACTIVEX not exists!!!!!!!!"
	echo "!!!!!!!!!! build error !!!!!!!!!"
	exit -1
fi

echo "$TARGET_WEBRA_ACTIVEX"
echo "$WEBRA_ACTIVEX_PATH"
ln -svf $TARGET_WEBRA_ACTIVEX $WEBRA_ACTIVEX_PATH
ln -svf $TARGET_WEBRA_ACTIVEX_TRUSTSITE $WEBRA_ACTIVEX_TRUSTSITE_PATH
#cp htdocs/activex/$TARGET_WEBRA_ACTIVEX $WEBRA_ACTIVEX_PATH
#cp htdocs/activex/$TARGET_WEBRA_ACTIVEX_TRUSTSITE $WEBRA_ACTIVEX_TRUSTSITE_PATH
#rm -rf htdocs/activex/activex
##rm -rf htdocs/activex/regtrustsite

ln -svf $TARGET_401_PAGE $WEBRA_401_PAGE

#ln -svf $TARGET_WEBRA_LOGO_IMAGE $WEBRA_LOGO_IMAGE_PATH
# cp -v $TARGET_WEBRA_LOGO_IMAGE $WEBRA_LOGO_IMAGE_PATH
echo "webra build complete!!"

