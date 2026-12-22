#!/bin/sh
for i in `seq 1 5000`
do
    echo $i
    ./n $i > in
    ./a < in > out
done