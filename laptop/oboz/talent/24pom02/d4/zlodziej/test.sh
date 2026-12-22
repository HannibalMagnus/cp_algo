green='\033[1;32m'
red='\033[0;31m'
blank='\033[0m'
for ((i = 0;;i++))
do
    python3 gen.py > in
    ./a < in > out_a
    ./b < in > out_b
    if diff -B -b -w out_a out_b
    then
        echo -ne "\rTest $i ${green}OK${blank}";
    else
        echo -ne "Test $i ${red}ZLE!!!!${blank}";
        exit 0; 
    fi
done
