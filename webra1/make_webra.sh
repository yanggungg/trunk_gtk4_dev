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
WEBRA_JQUERY_THEME_PATH=$HTDOCS/scripts/jquery/themes/ipx
WEBRA_WHEEL_JQUERY_THEME_PATH=$HTDOCS/styles/default/jquery_ui
WEBRA_IMAGE_PATH=$HTDOCS/images/images
WEBRA_ACTIVEX_PATH=$HTDOCS/activex/WebViewer.cab
WEBRA_ACTIVEX_TRUSTSITE_PATH=$HTDOCS/activex/regtrustsite.cab
WEBRA_LOGO_IMAGE_PATH=$HTDOCS/images/images/logo.png
WEBRA_401_PAGE=$HTDOCS/error/status-401.html

rm -v $WEBRA_401_PAGE
rm -v $WEBRA_STYLE_PATH
rm -v $WEBRA_LOGO_IMAGE_PATH
rm -v $WEBRA_IMAGE_PATH
rm -v $WEBRA_ACTIVEX_PATH
rm -v $WEBRA_ACTIVEX_TRUSTSITE_PATH
rm -v $WEBRA_JQUERY_THEME_PATH
rm -v $WEBRA_WHEEL_JQUERY_THEME_PATH

TARGET_JQUERY_THEME=ipx-base
TARGET_WHEEL_JQUERY_THEME=jquery_ui_base
TARGET_WEBRA_STYLES=styles_itx
TARGET_WEBRA_IMAGES=images_itx
TARGET_WEBRA_ACTIVEX=activex/WebViewer_ITX.cab
TARGET_WEBRA_ACTIVEX_TRUSTSITE=regtrustsite/regtrustsite_ITX.cab

#LOGO_PATH=../logo #for link
LOGO_PATH=$HTDOCS/images/logo #for copy
TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_default.png

TARGET_401_PAGE=status-401-normal.html

case "$VENDOR" in
  "NOVUS")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_novus.png
  TARGET_WEBRA_ACTIVEX=activex/WebViewer_novus.cab
  TARGET_WEBRA_ACTIVEX_TRUSTSITE=regtrustsite/regtrustsite_novus.cab
  ;;
  "LOGICOM")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_logicom.png
  ;;
  "ASP")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_asp.png
  TARGET_WEBRA_ACTIVEX=activex/WebViewer_asp.cab
  TARGET_WEBRA_ACTIVEX_TRUSTSITE=regtrustsite/regtrustsite_asp.cab
  ;;
  "DIGIMERGE")
  TARGET_WEBRA_ACTIVEX=activex/WebViewer_DIGIMERGE.cab
  TARGET_WEBRA_ACTIVEX_TRUSTSITE=regtrustsite/regtrustsite_digimerge.cab
  ;;
  "CBC")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_cbc.png
  TARGET_WEBRA_ACTIVEX=activex/WebViewer_CBC.cab
  TARGET_WEBRA_ACTIVEX_TRUSTSITE=regtrustsite/regtrustsite_cbc.cab
  ;;
  "MACE")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_mace.png
  ;;
  "HONEYWELL")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_honeywell.png
  ;;
  "VICON")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_vicon.png
  TARGET_WEBRA_STYLES=styles_vicon
  TARGET_JQUERY_THEME=ipx-vicon
  TARGET_WHEEL_JQUERY_THEME=jquery_ui_VICON
  TARGET_WEBRA_IMAGES=images_vicon
  ;;
  "GPS")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_gps.png
  ;;
  "QVS")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_qvs.png
  ;;
  "SUNSTATE")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_sunstate.png
  ;;
  "I3DVR")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_i3dvr.png
  ;;
  "KOBI")
    if [[ $MODEL =~ 'IPX' ]];
    then
      TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_kobi_easyip.png
    else
      TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_kobi.png
    fi
  ;;
  "VITEK")
  TARGET_WEBRA_ACTIVEX=activex/WebViewer_vitek.cab
  TARGET_WEBRA_ACTIVEX_TRUSTSITE=regtrustsite/regtrustsite_vitek.cab
    if [[ $MODEL =~ 'ANF' ]];
    then
      TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_vitek.png
    fi
    if [[ $MODEL =~ 'ATM' ]];
    then
      TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_vitek.png
    fi
    if [[ $MODEL =~ 'UTM' ]];
    then
      TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_vitek.png
    fi
  ;;
  "VIDECON")
    if [[ $MODEL =~ 'IPX' ]];
    then
      TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_videcon_hdip.png
    fi
    if [[ $MODEL =~ 'ANF4G' ]];
    then
      TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo-ahd.png
    fi
    if [[ $MODEL =~ 'ATM4G' ]];
    then
      TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo-ahd.png
    fi
  ;;
  "ORION")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_orion.png
  ;;
  "G4S")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_g4s.png
  ;;
  "AMBUSH")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_ambush.png
  ;;
  "CSI")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_csi.png
  ;;
  "QVS_RED")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_qvsred.png
  ;;
  "KMW")
  TARGET_WEBRA_LOGO_IMAGE=$LOGO_PATH/logo_kmw.png
  ;;
  "S1")
  TARGET_401_PAGE=error/status-401-s1.html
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
ln -svf $TARGET_JQUERY_THEME $WEBRA_JQUERY_THEME_PATH
ln -svf $TARGET_WHEEL_JQUERY_THEME $WEBRA_WHEEL_JQUERY_THEME_PATH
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
#rm -rf htdocs/activex/regtrustsite

ln -svf $TARGET_401_PAGE $WEBRA_401_PAGE

#ln -svf $TARGET_WEBRA_LOGO_IMAGE $WEBRA_LOGO_IMAGE_PATH
cp -v $TARGET_WEBRA_LOGO_IMAGE $WEBRA_LOGO_IMAGE_PATH
echo "webra build complete!!"

