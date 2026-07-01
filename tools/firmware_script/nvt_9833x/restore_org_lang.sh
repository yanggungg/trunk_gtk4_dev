#!/bin/bash
#This script is used at fw_upgrade.sh

echo "restore_org_lang.sh run"
echo "nf_multilang_string_utf8.txt -> resize/nf_multilang_string_utf8_new.txt"
echo "resize/nf_multilang_string_utf8_org.txt -> nf_multilang_string_utf8.txt"

cd ../../../data/lang/
mv nf_multilang_string_utf8.txt resize/nf_multilang_string_utf8_new.txt
mv resize/nf_multilang_string_utf8_org.txt nf_multilang_string_utf8.txt
