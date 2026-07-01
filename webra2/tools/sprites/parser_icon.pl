#!/usr/bin/perl -w

use strict;  
use warnings;   
my $file = "./stylesheets/screen.css";
my $save_file = "./stylesheets/sprites-icon.css";

my $errmsg = "\nUnable to open $file\n";  

# die $errmsg unless(open FILE, $file);  

main();  
sub main  
{  
  if(scalar(@ARGV) == 0){ exit(0); }  
  my $icontype = $ARGV[0];

  open(F, $file);  
  my @lines_ = <F>;  
  close(F);  

  my @lines;  
  my $rep_str;

  open(TEXT, ">$save_file");

  foreach my $line (@lines_){  
    $line = trimNewlines($line);  
    my @a = split(/\r/, $line);  

    foreach(@a){  
      $rep_str = parsing(@a);
      push(@lines, $_);  
      print TEXT $rep_str;
      
      
      # print(@a); 
      # print("\n"); 
    }  
  }  

  close TEXT;

  # print $rep_str;
  # printDS(\@lines); 
  # parsing_ptz(\@lines);
}  

sub trimNewlines  
{  
  my $string = shift;  
  $string =~ s/[\r|\n]+$//;  
  return $string;  
}  

sub printDS  
{  
  my $ds = shift;  
  use Data::Dumper;   
  print Dumper @$ds;  
  print "\n";  
}  

sub parsing
{
  my $string = shift;

  if((index $string, "_d {") != -1) {
    $string =~ s/_d \{/ \{/g;

    return "button:disabled > $string\n";
  }
  
  if((index $string, "_o {") != -1) {
    $string =~ s/_o \{/ \{/g;
    
    return "button:hover:enabled > $string\n";
  }
  
  if((index $string, "_p {") != -1) {
    $string =~ s/_p \{/ \{/g;
    
    return "button:active:enabled > $string\n";
  }

  $string =~ s/_n \{/ \{/g;
  return "$string\n";

  # my $ds = shift;  
  # use Data::Dumper;   
  
  
}