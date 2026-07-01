

MODEL=$1
VENDOR=$2
PWD=`dirname $0`
BPLAYER="$PWD/htdocs/bplayer.zip"

rm -rf $BPLAYER

if [[ $MODEL =~ 'UTM5G' ]] || [[ $MODEL =~ 'UTM5X' ]] || [[ $MODEL =~ 'IPXM' ]] || [[ $MODEL =~ 'IPX_0412M4' ]]  || [[ $MODEL =~ 'IPX_0412M4' ]]\
	|| [[ $MODEL =~ 'P5' ]] || [[ $MODEL =~ 'M5' ]]; then
	echo "##########################################################################"
	echo "## make bplayer symbolic link."
	echo "##########################################################################"
	ln -s "/tmp/bplayer.zip" $BPLAYER
else
	echo "##########################################################################"
	echo "## make bplayer.zip."
	echo "##########################################################################"
	zip -rjv $BPLAYER "$PWD/../data/bplayer" -x \*svn\*
fi

