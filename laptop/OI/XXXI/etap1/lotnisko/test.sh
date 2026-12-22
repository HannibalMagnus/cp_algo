clear
for ((i = 1;;i++))
do
    echo $i
    # python3 gen.py > in
    ./a < TestsBud/in/test$i.in > out_a
    # ./b < in > out_b
    diff -w out_a TestsBud/out/test$i.out || break
done