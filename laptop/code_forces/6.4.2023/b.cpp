#include <iostream>
typedef long long ll;

using namespace std;

ll a, b;

int cost(int m) {
    return m + 1 + (a - 1) / m + (b - 1) / m;
}

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        scanf("%lld%lld", &a, &b);
        int mn = 1000000000;
        for (ll m = 1; m * m <= 100 * max(a, b); m++) {
            mn = min(mn, cost(m));
        }
        printf("%d\n", mn);
    }
}