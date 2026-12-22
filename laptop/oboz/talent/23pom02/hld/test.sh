clear
for i in `seq 1 1000`
do
    echo $i
    python3 gen.py > in
    ./a < in > a_out
    ./b < in > b_out
    diff a_out b_out || break
done