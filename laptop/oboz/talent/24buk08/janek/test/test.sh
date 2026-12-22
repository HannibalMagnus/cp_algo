green='\033[1;32m'
red='\033[0;31m'
blank='\033[0m'
for ((i = 270;;i++))
do
    echo $i
    ./gen $i > in
    time ./a < in > out_a
done
