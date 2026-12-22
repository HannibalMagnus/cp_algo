green='\033[1;32m'
red='\033[0;31m'
blank='\033[0m'
for ((i = 0;;i++))
do
    ./gen $i > in
    ./c < in > out_c
    ./b < in > out_b
    if diff -b -w out_c out_b
    then
        echo -ne "\rTest $i ${green}OK${blank}";
    else
        echo -ne "Test $i ${red}ZLE!!!!${blank}";
        exit 0; 
    fi
done
