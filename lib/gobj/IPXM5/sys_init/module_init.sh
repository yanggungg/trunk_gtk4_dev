./module_init cfg_NVR_ITX_SINGLE.dtb 0 0 1 1 0 &

#Must
sleep 5

echo "Set flcd300 Sharpness"
# cd /proc/flcd300
echo 0 1 0 0 > /proc/flcd300/sharpness

echo "Set flcd300 ygamma"
#echo 0 1 1 "80,128,176,224,256,304,356,466,550,650,772,920,1050,1187,1451,1631" > /proc/flcd300/ygamma
#echo 0 1 2 "1832,2103,2381,2690,3015,3238,3398,3502,3606,3700,3783,3854,3915,3976,4036,4080" > /proc/flcd300/ygamma
#echo 0 1 1 "50,90,130,168,205,240,273,305,420,530,635,745,1040,1330,1600,1870" > /proc/flcd300/ygamma
#echo 0 1 2 "2150,2500,2820,3100,3360,3580,3678,3772,3815,3858,3898,3938,3978,4017,4056,4095" > /proc/flcd300/ygamma
echo 0 0 > /proc/flcd300/hue
echo 0 0 > /proc/flcd300/hue_sat
echo 0 1 1 "31,63,95,128,161,193,225,256,384,512,640,768,1024,1280,1536,1792" > /proc/flcd300/ygamma
echo 0 1 2 "2048,2304,2560,2816,3072,3328,3456,3584,3647,3712,3777,3840,3903,3968,4033,4095" > /proc/flcd300/ygamma

if [ $1 = "2"  ]
then
echo "Sub Display"
echo "Set flcd300_1 Sharpness"
# cd /proc/flcd300
echo 0 1 0 0 > /proc/flcd300_1/sharpness

echo "Set flcd300_1 ygamma"
#echo 0 1 1 "50,90,130,168,205,240,273,305,420,530,635,745,1040,1330,1600,1870" > /proc/flcd300_1/ygamma
#echo 0 1 2 "2150,2500,2820,3100,3360,3580,3678,3772,3815,3858,3898,3938,3978,4017,4056,4095" > /proc/flcd300_1/ygamma
echo 0 0 > /proc/flcd300_1/hue
echo 0 0 > /proc/flcd300_1/hue_sat
echo 0 1 1 "31,63,95,128,161,193,225,256,384,512,640,768,1024,1280,1536,1792" > /proc/flcd300_1/ygamma
echo 0 1 2 "2048,2304,2560,2816,3072,3328,3456,3584,3647,3712,3777,3840,3903,3968,4033,4095" > /proc/flcd300_1/ygamma

#echo 0 1 1 "80,128,176,224,256,304,356,466,550,650,772,920,1050,1187,1451,1631" > /proc/flcd300_1/ygamma
#echo 0 1 2 "1832,2103,2381,2690,3015,3238,3398,3502,3606,3700,3783,3854,3915,3976,4036,4080" > /proc/flcd300_1/ygamma
fi

# echo "Set flcd300 brightness"
# echo 0 30 > brightness

# echo "Set flcd300 contrast"
# echo 0 105 0 > contrast
# cd -

