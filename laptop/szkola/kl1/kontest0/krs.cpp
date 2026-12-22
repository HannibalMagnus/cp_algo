#include <iostream>
typedef long long ll;

using namespace std;

int main() {
    int n;
    ll mn = 1e18 + 2137, mx = -1;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        ll x;
        scanf("%lld", &x);
        mn = min(mn, x);
        mx = max(mx, x);
    }
    printf("%lld\n", mx - mn - n + 1);
}