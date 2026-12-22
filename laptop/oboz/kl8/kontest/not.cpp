#include <iostream>
#include "notlib.h"

using namespace std;

int main() {
    int n = init();
    int l = n, r = n*2137;
    while (l < r) { 
        int mid = (l + r) / 2;
        if (getHeight(mid) > 0) r = mid;
        else l = mid + 1;
    }
    int S = r;
    int mn = 1e9;
    for (int i = 1; i <= n; i++) {
        if (S / i) {
            int x = getHeight(S / i) * (S / i);
            if (x) {
                mn = min(mn, x);
            }
        }
    }
    answer(mn);
}