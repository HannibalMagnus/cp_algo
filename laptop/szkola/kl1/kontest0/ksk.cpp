#include <iostream>
#include <cmath>

using namespace std;

int main() {
    int c = 0;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            char ch;
            scanf("%c", &ch);
            if (ch == '#') c++;
        }
    }
    int scr = 1;
    while (scr * scr < c) scr++;
    printf("%d\n", scr);
}