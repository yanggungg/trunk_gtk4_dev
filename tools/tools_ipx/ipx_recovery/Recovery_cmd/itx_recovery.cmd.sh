#!/bin/sh
mkimage -T script -C none -a 84000000 -n 'Script File' -d itx_recovery.cmd itx_recovery.cmd.img
chmod 755 itx_recovery.cmd.img
#mv anf1648_uboot.cmd.img ../../_anf_1648
