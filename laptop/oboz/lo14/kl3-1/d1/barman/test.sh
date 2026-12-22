green='\033[1;32m'
red='\033[0;31m'
blank='\033[0m'
for ((i = 15;;i++))
do
    ./gen $i > in
    ./c < in > out_c
    ./d < in > out_d
    if diff -b -w out_c out_d
    then
        echo -ne "\rTest $i ${green}OK${blank}";
    else
        echo -ne "Test $i ${red}ZLE!!!!${blank}\n";
        exit 0; 
    fi
done
