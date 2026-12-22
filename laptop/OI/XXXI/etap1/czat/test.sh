Dir="cza"
Program="./b"
# Dir="cza-tests/cza"
for ((i = 1;;i++))
do
    echo -ne "\r$i"
    cp $Dir/in/cza$i.in in.txt
    cp $Dir/out/cza$i.out out.txt
    # python3 gen.py > in
    $Program < in.txt > out_a.txt
    # ./b < in > out_b
    diff -w out_a.txt out.txt || break
done