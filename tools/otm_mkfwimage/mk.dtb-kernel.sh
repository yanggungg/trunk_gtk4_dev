#!/bin/sh


OBJCOPY=${CROSS_COMPILE}objcopy
F_DTB=mpc8315erdb.dtb
F_KERNEL=uImage
F_DK=otm.dtb-uImage

#$OBJCOPY --gap-fill=0xff --pad-to=0xFFF20000 -O binary $F_DTB $F_DTB.128k
dd if=$F_DTB of=$F_DTB.128k bs=128k count=1 conv=sync
cat $F_DTB.128k $F_KERNEL > $F_DK

rm -rf $F_DTB.128k

