green='\033[1;32m'
red='\033[0;31m'
blank='\033[0m'
for ((i = 0;;i++))
do
    ./gen $i > in
    ./a < in > out_a
    cat in out_a > in_c
    ./c < in_c > out_c
    if diff -b -w out_c ok
    then
        echo -ne "\rTest $i ${green}OK${blank}";
    else
        echo -ne "Test $i ${red}ZLE!!!!${blank}\n";
        exit 0; 
    fi
done
