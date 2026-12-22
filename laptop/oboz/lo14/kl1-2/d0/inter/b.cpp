#include <iostream>
#include "cgdzlib.h"

using namespace std;

bool check(int x, int n) {
    for (int i = 2; i <= n; i++) {
        if (f(1, i, x) == 1) return true;
    }
    return false;
}

int bin_search(int n) {
    int l = 2, r = n;
    while (l < r) {
        int mid = (l + r) / 2 + 1;
        if (check(mid, n)) l = mid;
        else r = mid - 1;
    }
    return l;
}

int main() {
    int n = inicjuj();
    if (n == 1) {
        odpowiedz(1);
        return 0;
    } else {
        int a, d = bin_search(n);
        for (int i = 2; i <= n; i++) {
            if (f(1, i, d) == 1) {
                a = i;
                break;
            }
        }
        for (int i = 1; i <= n; i++) if (i != a) {
            if (f(a, i, n - 1)) {
                if (g(a, i) == 1) odpowiedz(i);
                else odpowiedz(a);
                return 0;
            }
        } 
    }
}