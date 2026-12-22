clear
for i in `seq 1 10000`; do
    echo $i;
    python3 gen.py > in
    ./c2 < in > outa
    ./c < in > outb
    diff -w outa outb || break
done