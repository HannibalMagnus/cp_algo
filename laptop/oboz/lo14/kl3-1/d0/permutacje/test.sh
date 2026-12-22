green='\033[1;32m'
red='\033[0;31m'
blank='\033[0m'
for ((i = 0;;i++))
do
    ./gen $i > in
    # ./a < in > out_a
    # ./b < in > out_b
    # if diff -b -w out_a out_b
    # then
    #     echo -ne "\rTest $i ${green}OK${blank}";
    # else
    #     echo -ne "Test $i ${red}ZLE!!!!${blank}\n";
    #     exit 0; 
    # fi
    python3 run.py 1 ./zgasoc ./a in
done
