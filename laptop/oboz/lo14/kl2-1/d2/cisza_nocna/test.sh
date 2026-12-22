for ((i = 0;;i++))
do
    echo -ne "\r$i"
    python3 gen.py > in
    ./a < in > out_a
    ./b < in > out_b
    diff -w out_a out_b || break
done
