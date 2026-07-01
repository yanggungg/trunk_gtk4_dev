#!/bin/bash

export PERL_MM_USE_DEFAULT=1

export PERL_LOCAL_LIB_ROOT="$PERL_LOCAL_LIB_ROOT:$HOME/perl5";
export PERL_MB_OPT="--install_base $HOME/perl5";
export PERL_MM_OPT="INSTALL_BASE=$HOME/perl5";
export PERL5LIB="$HOME/perl5/lib/perl5:$PERL5LIB";

check_modules() {

  for mod in $@
  do
    echo "check_modules $mod"
    perl -M$mod -e 1 2> /dev/null

    if [ "$?" != "0" ] ;
    then
      echo "error (not found) $mod"
      return 2
    fi
  done
}

check_modules $*

if [ "$?" != "0" ];
then
  echo "./cpanm --notest --local-lib $HOME/perl5 $*"
  ./cpanm -v --notest --local-lib $HOME/perl5 $*
fi


