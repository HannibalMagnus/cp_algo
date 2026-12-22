#include <iostream>
typedef long long ll;
const int mod = 10;

using namespace std;

ll digits[10];

int exp(int a, int b) {
    if (b == 0) {
        return 1;
    }
    int c=exp(a, b / 2);
    if (b % 2 == 0) {
        return (c * c) % mod;
    }
    return (((c * c) % mod) * a) % mod;
}

int main() {
    ll n;
    scanf("%lld", &n);
    while (n > 0) {
        for (int i = 2; i < 10; i++) {
            digits[i] += (n + 9) / 10;
            if (n % 10 < i) digits[i]--;
            // printf("%d: %lld\n", i, digits[i]);
        }
        n /= 10;
    }
    // printf("------------------------\n");
    ll x = min(digits[2], digits[5]);
    digits[2] -= x;
    digits[5] -= x;
    ll scr = 1;
    for (int i = 2; i < 10; i++) {
        printf("%d: %lld\n", i, digits[i]);
        scr *= exp(i, digits[i]);
    }
    scr %= mod;
    printf("%lld\n", scr);
}