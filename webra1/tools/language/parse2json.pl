#!/usr/bin/perl
#!/usr/bin/perl -w

package parse2web;

use strict;

use POSIX ();
our $uname;
our $machine;
our $pllib;

@$uname = POSIX::uname();
$machine = @$uname[4];

use Text::CSV_XS;
use Tie::IxHash;

#use Text::Capitalize;

our $langfile = "nf_multilang_string_utf8.txt";
#my $langfile = "nf_multi_language_table_v1.20.txt"; ## TODO test

our @idxes;
our @texts;
our @rows;

our $log;

our $csv = Text::CSV_XS->new( {sep_char => "\t"} );

binmode STDOUT, ':utf8';

open my $hsfh, ">:encoding(utf8)", "hashjson" or die "hashjson.txt: $!";

open my $lfh, ">:encoding(utf8)", "log2json" or die "log2json: $!";

# LOG
# 0: OK
# 1: value blank ( replace by old )
# 2: value blank ( replace by old english )
# 3: including % ( use old )
# 4: including % ( use old english)
# 5: including % ( use language as it is )
our @LOG_MESSAGE = ( 
  'OK    ', 
  'OLD   ', 
  'OLDEN ',
  '% OLD ',
  '%OLDEN',
  '%OK   ',
  'KEY   ',
  'ENG   ',
  'ERROR ',
  '__END_',
);

our $USE_AMP = 1;

sub trim {
  my $string = $_;
  $string =~ s/^\s*(.*)\s*$/$1/;
  return $string;
}

############################
# make hash for old webra
############################
open my $old, "<:encoding(utf8)", "oldwebralangjson.txt" or die "oldwebralangjson.txt: $!";

my $oldlang = {};

$csv->column_names ($csv->getline ($old) );
while ( my $hr = $csv->getline($old) ) {
  my $key = $hr->{'Key'};
  my $en = $hr->{'EN'};
  my $enuk = $hr->{'ENUK'};
  my $ko = $hr->{'KO'};

  $oldlang->{$key} = {
    "English" => $hr->{'EN'},
    "English(UK)" => $hr->{'ENUK'},
    "Korean" => $hr->{'KO'},
  };

  #print "$key: $oldlang->{$key}{'English'}: $oldlang->{$key}{'Korean'}\n";
}

close $old;

sub message
{
  my $now = localtime();

  print "[$now] $_[0]";
}

##############################
# make hash for lang table
##############################
open my $fh, "<:encoding(utf8)", $langfile or die "$langfile: $!";

our $lang_names = ();

our $cols = $csv->getline($fh);
foreach my $lname ( @$cols) {
  next if $lname =~ /No$/i;
  next if $lname =~ /^source.*/i;
  next if $lname =~ /^End/;
  push @$lang_names, $lname;
}

print "Making languages :\n @$lang_names\n";

$csv->column_names ( $cols );

$csv->getline ($fh); # skip <VER>

our $langeng = {};

#foreach my $lang ( keys %languages ) {
# my $col = $languages{$lang}{'col'};
# my $ofname = $languages{$lang}{'output'};
foreach my $lang ( @$lang_names ) {
  my $col = $lang;
  my $ofname = "./newlang/$lang/languageData.js";
  my $rootofname = "./newlang/languageData.js";

  my $langs = {};
  my $txt;
  my $ofh;
  my $rootofh;
  mkdir "./newlang/$lang",0775;
  open $ofh, ">:encoding(utf8)", $ofname or die "$ofname: $!";

  print $ofh "define({\n";  #기본 언어

  message("Making language table [$ofname] for language ID [$lang] .....\n");

  if($lang eq "english"){
    open $rootofh, ">:encoding(utf8)", $rootofname or die "$rootofname: $!";

    print $rootofh "define({\n";  
    print $rootofh "  \"root\": {\n"; 

    while ( my $hr = $csv->getline_hr($fh) ) {   
      my $no = $hr->{ $cols->[0] };
      my $src = $hr->{ $cols->[1] };
      my $txt = $hr->{ $col };

      print $rootofh "    \"$src\" : \"$txt\",\n";

    }

    print $rootofh "    \"\" : \"\"\n"; 
    print $rootofh "  },\n";  

    foreach my $lang ( @$lang_names ) {
      print $rootofh "  \"$lang\" : true,\n";
    }

    print $rootofh "  \"\" : false\n";  
    print $rootofh "})\n";  
    close $rootofh; 

    seek($fh, 0, 0);
  }
  
  # make hash for current language
  while ( my $hr = $csv->getline_hr($fh) ) {   
    my $no = $hr->{ $cols->[0] };
    my $src = $hr->{ $cols->[1] };
    my $eng_key = $hr->{ $cols->[2]};
    my $txt = $hr->{ $col };

    #$langs->{$no} = {
    #  src => $src,
    #  txt => $txt
    #};
    
    $langs->{$src} = {
      src => $src,
      txt => $txt
    };

    # make static hash for english language
    if( $col eq "English" ) {
      #$langeng->{$no} = {
      #  src => $src,
      #  txt => $txt
      #};
      $langeng->{$src} = {
        src => $src,
        txt => $txt
      };
    }

    # LOG
    # 0: OK
    # 1: value blank ( replace by old )
    # 2: value blank ( replace by old english )
    # 3: including % ( use old )
    # 4: including % ( use old english)
    # 5: including % ( use language as it is )
    # 6: Use Key
    # 7: Use English
    # 8: Error
    if ( $txt =~ /^$/ || $txt =~ /#N\/A/ ) {
      # language is not translated yet (or not matched)
      
      # $txt = $hr->{$src}{'english'};
      if ( $eng_key =~ /^$/ || $eng_key =~ /#N\/A/ ) {
        $txt = $src;
        $log = 6;
      } else {
        $txt = $eng_key;
        $log = 7;
      }
    
    } else {
      $txt = $txt;
      $log = 0;
    }


    print $lfh "[$LOG_MESSAGE[$log]]$src|hr|$txt| <== SRC[$langs->{$hr}{'src'}]|OLD[$oldlang->{$src}{$col}]|LANG[$col]\n";
    print $ofh "  \"$src\" : \"$txt\",\n";
  }

  print $ofh "  \"\" : \"\"\n";

  print $ofh "});";
  close $ofh;

  @rows = ();

  seek($fh, 0, 0);
}

close $fh;

# close $lfh;

close $hsfh;

