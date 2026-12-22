#include <iostream>
typedef long long ll;

using namespace std;

int D(ll n) {
    if (n < 10) {
        int scr = 1;
        for (int i = 2; i <= n; i++) {
            scr *= i;
        }
        while (scr % 10 == 0) scr /= 10;
        scr %= 10;
        return scr;
    }
    if ((n / 10) % 2) return (4 * D(n / 5) * D(n % 10)) % 10;
    return (6 * D(n / 5) * D(n % 10)) % 10;
}

int main() {
    ll n;
    scanf("%lld", &n);
    printf("%d\n", D(n));
}