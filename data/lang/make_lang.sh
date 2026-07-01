#!/bin/bash

iconv -f ucs2 -t utf-8 *nf_multi_language_table_*.txt > tmp.txt
sed 's/"//g' tmp.txt > nf_multilang_string_utf8.txt
rm -rf tmp.txt
