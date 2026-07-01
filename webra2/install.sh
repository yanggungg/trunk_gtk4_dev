#!/bin/sh

if [ -z "$1" ];
then
  echo "===== TARGET PATH is EMPTY, no copy is installed to FW ======="
  exit 
fi

WEBRA_PATH=webra
FW_FILESYS_PATH=$1

echo "========== Copying WEBRA files to $FW_FILESYS_PATH ==========="
WEBRA_SRC_PATH=$(dirname $0)
srcfiles=( $( cat $WEBRA_SRC_PATH/srcfiles ) )

FW_WEBRA_PATH=$FW_FILESYS_PATH/$WEBRA_PATH

rm -rvf $FW_WEBRA_PATH 2> /dev/null
install -dv $FW_WEBRA_PATH

for src in ${srcfiles[@]}
do
  echo "PROCESS for $WEBRA_SRC_PATH/$src"
  if [[ -n "`echo $src | grep "^-.*" 2> /dev/null`" ]];
  then
    rmfile=`expr "$src" : '-\(.*\)'`
    echo "$rmfile removing"
    rm -rfv $FW_WEBRA_PATH/$rmfile 2> /dev/null
  elif [[ -n "`echo $src | grep "^+.*" 2> /dev/null`" ]];
  then
    src=`expr "$src" : '+\(.*\)'`
    if [ -d $WEBRA_SRC_PATH/$src ];
    then
      echo "$src is ISDIR: make DIR for $src"
      install -dv $FW_WEBRA_PATH/$src
    fi
  else
    if [ -d $WEBRA_SRC_PATH/$src ];
    then
      echo "$src is ISDIR: make DIR for $src"
      install -dv $FW_WEBRA_PATH/$src
      cp -av $WEBRA_SRC_PATH/$src/* $FW_WEBRA_PATH/$src/
    elif [ -L $WEBRA_SRC_PATH/$src ];
    then
      echo "$src is SYMLINK: copy $orig"

      orig_file=$(readlink -f $WEBRA_SRC_PATH/$src)

      rm -f $FW_WEBRA_PATH/$src
      cp -afvL $orig_file $FW_WEBRA_PATH/$src
    else
      cp -afv $WEBRA_SRC_PATH/$src $FW_WEBRA_PATH/$src
    fi
  fi
done

cd $FW_WEBRA_PATH
find . -name .svn -print0 | xargs -0 rm -rf
find ./htdocs/ -type 'f' -a \( -name '*.css' -o -name '*.js' -o -name '*.htm*' -o -name '*.xml' -o -name '*.json' \) -a ! -name '*.gz' -exec gzip {} \;
cd -
echo "========== Copied WEBRA files ==================="

