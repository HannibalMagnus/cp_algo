# program do uruchamiania testow do zadania Hanoj
# autor Piotr Guzinski
# modyfikacja Maciej Boron
green='\033[1;32m'
red='\033[0;31m'
reset='\033[0m'
in_dir="in2"
out_dir="out2"

#ostatni test, wynik naszege programu, to co wipisze sprawdzarka oraz wszystkie pliki wykonywalne znajda sie w katalogu ./bin
mkdir ./bin

# Bedzimy sprawdzac wyscie programu o nazwie han.cpp
# jakies losowe flagi pomagajace w szukaniu wyciekow pamieci
# g++ -Wall -Werror -Wextra -Wshadow -Wuninitialized -std=c++23 -fsanitize=address -o bin/gen gen.cpp
# g++ -Wall -Werror -Wextra -Wshadow -Wuninitialized -std=c++23 -fsanitize=address -o bin/chk chk.cpp
# g++ -Wall -Werror -Wextra -Wshadow -Wuninitialized -std=c++23 -fsanitize=address -o bin/han a.cpp

#wygenerujemy t testow
t=100

for((i = 1; i <= t; ++i)) do
    in=$in_dir/m$i.in
    ./bin/han < $in > bin/han_out
    # ./bin/chk ./plik < <(cat $in bin/han_out) > bin/chk.out
    head -n 1 bin/han_out > bin/out1
    if ! diff -b -w bin/out1 $out_dir/m$i.out; then
        echo -e "Test $i ${red}ZLE$reset"
        exit 1
    fi
    # if ! cmp -s -- bin/chk.out <(printf 'C\n' ); then
    #     echo -e "Test $i ${red}ZLE$reset"
    #     exit 1
    # fi
    echo -ne "Test $i ${green}OK$reset\r"

done

# for((i = 1; i <= t; ++i)) do

#     ./bin/gen > bin/m.in
#     ./bin/han < bin/m.in > bin/han.out
#     ./bin/chk ./plik < <(cat bin/m.in bin/han.out) > bin/chk.out

#     echo "Test $i:" 
#     cat bin/chk.out

#     if ! cmp -s -- bin/chk.out <(printf 'C\n' ); then
#         # Gdy nasz wynik okaze sie niepoprawny program zakonczy dzialanie dzieki temu mozemy odzyskac ten test (znajduje sie on w katalogu ./bin)
#         exit 1
#     fi

#     # ponizsza czesc generuje testy do folderu in (jesli sie ja odkomentuje):
#     # mkdir in
#     #  in/han$i.in <(cat bin/m.in)
    
# done