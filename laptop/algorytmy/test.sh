g++ a.cpp -o a
g++ b.cpp -o b
g++ gen.cpp -o gen
rm -r test
mkdir test
for((i = 1; ; i++)); do
	echo $i;
	mkdir test/$i
	./gen $i > test/$i/in
	./a < test/$i/in > test/$i/a_out
	./b < test/$i/in > test/$i/b_out
	diff -w test/$i/a_out test/$i/b_out || break
done