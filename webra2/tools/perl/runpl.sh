#!/bin/bash

export PERL_MM_USE_DEFAULT=1

export PERL_LOCAL_LIB_ROOT="$PERL_LOCAL_LIB_ROOT:$HOME/perl5";
export PERL_MB_OPT="--install_base $HOME/perl5";
export PERL_MM_OPT="INSTALL_BASE=$HOME/perl5";
export PERL5LIB="$HOME/perl5/lib/perl5:$PERL5LIB";

exe=$1
run=$@

if [ ! -z `which $exe 2> /dev/null` ];
then
  run=$@
else
  run="perl $HOME/perl5/bin/$@"
fi

$run

