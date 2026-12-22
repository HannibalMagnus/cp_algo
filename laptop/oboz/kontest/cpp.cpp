#include <iostream>

using namespace std;

int exp(double a, double b, int mod) {
    if (b == 0) {
        return 1;
    }
    if (b == 1) {
        return a % mod;
    }
    int c=exp(a, b / 2, mod);
    if (b % 2 == 0) {
        return c * c;
    }
    return c * c * a;
}

int main() {
    int q;
    cin >> q;
    while (q--) {
        int y;
        double b, x, k;
        cin >> b >> x >> y >> k;
        cout << (((x * exp(b, k-1, y)) % y) / y) * b - ((((x * exp(b, k-1, y)) % y) / y) * b) % 1;
    }
}