clear
for i in `seq 1 5000`
do
	echo $i
	python3 gen.py > in
	./sen < in > a_out
	./senb < in > b_out
	diff a_out b_out || break
done

