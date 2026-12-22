#include <iostream>

using namespace std;

const int mod = 1000000007;

int miara(int a, int b) {
    if (a > b) swap(a, b);
    if (a == 0) return 0;
    return miara(b % a, a) + 1;
}

int main() {
    int q;
    scanf("%d", &q);
    while (q--) {
        int a, b;
        scanf("%d%d", &a, &b);
        if (a < b) swap(a, b);
        int x = 1, y = 1, scr = 1;
        while (x + y <= a && x <= b) {
            x += y;
            y = x - y;
            scr++;
        }
        printf("%d ", scr);
        
    }
}