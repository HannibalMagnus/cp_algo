for ((i=1;i<50;i++))
do
	./gen $i > mx_in
	time ./j < mx_in > /dev/null
done
