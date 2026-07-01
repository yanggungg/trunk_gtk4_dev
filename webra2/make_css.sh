PWD=`dirname $0`
STYLES=$PWD/web/app/styles

cat $STYLES/main.css \
$STYLES/widget.css \
$STYLES/header.css \
$STYLES/archive/archive-devicesetup.css \
$STYLES/archive/archive-new.css \
$STYLES/archive/archive-reserved.css \
$STYLES/archive/archive.css \
$STYLES/live/live.css \
$STYLES/live/live-left.css \
$STYLES/live/live-right.css \
$STYLES/live/live-toolbar.css \
$STYLES/search/search.css \
$STYLES/search/search-time.css \
$STYLES/search/search-event.css \
$STYLES/search/search-pos.css \
$STYLES/search/search-dva.css \
$STYLES/setup/setup.css \
$STYLES/setup/setup-general.css \
$STYLES/setup/setup-menu.css \
$STYLES/session/session.css \
$STYLES/info.css \
$STYLES/login.css \
$STYLES/ptz/ptz.css \
$STYLES/module/player/player.css \
$STYLES/module/slider/angular-range-slider.css | \
sed -r ':a; s%(.*)/\*.*\*/%\1%; ta; /\/\*/ !b; N; ba' | \
tr -d '\r' | tr -d '\t' | tr -d '\n' | tr -s ' ' ' ' > $STYLES/main.min.css