pushd .
cd alarm_in
make clean
make
cp -av alarm_in.ko ../
popd

pushd .
cd alarm_out
make clean
make
cp -av alarm_out.ko ../
popd

pushd .
cd board_pp
make clean
make
cp -av board_pp.ko ../
popd

pushd .
cd edid
make clean
make
cp -av itx_edid.ko ../
popd

pushd .
cd key
make clean
make
cp -av key.ko ../
popd

pushd .
cd keypad
make clean
make
cp -av keypad.ko ../
popd

