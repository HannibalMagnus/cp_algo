for ((i = 20; ;i++))
do
    ./gen $i > gen_in
    ./d < gen_in > out1
    ./d2 < gen_in > out2
    if diff out1 out2; then
        echo -ne "\rTest $i \x1b[38;2;75;255;75mOK\x1b[0m"
    else
        echo -ne "\rTest $i \x1b[38;2;255;75;75mŹLE\x1b[0m"
        break
    fi
done