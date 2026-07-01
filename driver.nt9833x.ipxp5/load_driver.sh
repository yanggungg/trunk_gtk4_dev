
if [ $1 = "_IPX_32P5" ]
then
	/NFDVR/micom_init
	insmod /NFDVR/driver/drv_micom.ko
	echo "To Do.. for irda driver"
#	insmod /lib/modules/4.9.44+/hdal/irda/irda.ko gpio_num=52
fi

# board_pp.ko 보다 먼저 로딩 해야 한다.
echo "### Set novatek output pinmux ###"
mem w 0x2F0010008 0x100

insmod /NFDVR/driver/lt8618sxb.ko
insmod /NFDVR/driver/es8311.ko

insmod /NFDVR/driver/board_pp.ko
insmod /NFDVR/driver/alarm_out.ko
insmod /NFDVR/driver/keypad.ko
#insmod /NFDVR/driver/remocon.ko
insmod /NFDVR/driver/alarm_in.ko
insmod /NFDVR/driver/key.ko
#insmod /NFDVR/driver/jog.ko
#insmod /NFDVR/driver/shuttle.ko
insmod /NFDVR/driver/itx_edid.ko

insmod /NFDVR/driver/ip804.ko
#insmod /NFDVR/driver/itx_decoder.ko
#insmod /NFDVR/driver/pcf8574.ko
#insmod /NFDVR/driver/drv_ext.ko

