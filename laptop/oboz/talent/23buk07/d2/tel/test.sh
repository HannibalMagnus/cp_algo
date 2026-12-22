for ((i = 3208;;i++))
do
    echo \r$i
    python3 gen.py > in
    ./a < in > out
    diff -w out ok || break
done