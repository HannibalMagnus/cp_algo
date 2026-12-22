green='\033[1;32m'
red='\033[0;31m'
blank='\033[0m'
for ((i = 0;;i++))
do
    ./gen $i > in
    python3 run.py 1 ./wiesoc ./a in > out_a
    head -n 1 out_a > out
    # ./a < in > out_a
    # ./b < in > out_b
    if diff -b -w git out
    then
        echo -ne "\rTest $i ${green}OK${blank}";
    else
        echo -ne "Test $i ${red}ZLE!!!!${blank}\n";
        exit 0; 
    fi
done
