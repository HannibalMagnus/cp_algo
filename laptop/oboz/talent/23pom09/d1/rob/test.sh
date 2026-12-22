for ((i = 0;;i++))
do
    echo $i
    python3 gen.py > in
    # ./a < in > out_a
    ./b < in > out_b
    diff -w ok.txt out_b || break
done