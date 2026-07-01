echo "### Set novatek output pinmux ###"
mem w 0x2F0010008 0x100

insmod /NFDVR/driver/es8311.ko
insmod /NFDVR/driver/board_pp.ko
insmod /NFDVR/driver/alarm_out.ko
insmod /NFDVR/driver/keypad.ko
insmod /NFDVR/driver/alarm_in.ko
insmod /NFDVR/driver/itx_edid.ko
insmod /NFDVR/driver/ip804.ko


