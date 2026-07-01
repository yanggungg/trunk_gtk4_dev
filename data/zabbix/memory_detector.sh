#while true; do  
list=$(pidof nf_host)
data=$(cat /proc/$list/smaps)

i=$(echo "0")
counting=$(echo "0")
restart=$(echo "0")
trace=$(echo "0")
if  [ "$1" ==  "heap" ]
then
	trace=$(echo "[heap]")
elif  [ "$1" ==  "stack" ]
then
	trace=$(echo "[stack]")
elif  [ "$1" ==  "vectors" ]
then
	trace=$(echo "[vectors]")
else 
	trace=$1
fi

for var in $data 
do 
	
	if  [ $trace ==  $var ]
	then
		counting=$(echo "1")
	fi
	
	if [ "$counting" ==  "1" ]
	then
		a=$(($i+1))
		i=$a
		if [ "$i" == 21 ]
		then
			counting=$(echo "0")
			i=$(echo "0")
			restart=$(echo "1")
			echo $var
			break
		fi
		
	fi
	
	
	
done

#done
