#!/bin/sh
for i in `seq 5000`
do
    echo $i
    python3 gen.py > in.txt
    ./a < in.txt > outa.txt
    ./b < in.txt > outb.txt
    diff -w outa.txt outb.txt || break
done