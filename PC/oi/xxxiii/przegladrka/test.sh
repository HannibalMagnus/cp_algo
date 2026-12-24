green='\033[1;32m'
red='\033[0;31m'
blank='\033[0m'
dir='testy'
for ((i = 1;i<=1100;i++))
do
    ./a < $dir/$i.in > out_a
    if diff -b -w out_a $dir/$i.out
    then
        echo -ne "\rTest $i ${green}OK${blank}";
    else
        echo -ne "Test $i ${red}ZLE!!!!${blank}\n";
        exit 0;
    fi
done
echo -e "\nCeterum autem censeo Carthaginem esse servandam!"