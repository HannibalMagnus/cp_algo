#include <iostream>
typedef long long ll;
const ll mod = 1000000007;

using namespace std;

ll exp(ll a, ll b) {
    if (b == 0) return 1;
    ll c = exp(a, b / 2);
    if (b % 2 == 0) return (c * c) % mod;
    return (((c * c) % mod) * a) % mod;
}

void div(ll *a, ll b) {
    *a *= exp(b, mod - 2);
    *a %= mod;
}

ll sum_sqr(ll x) {
    ll scr = (((x * (x + 1)) % mod) * (2 * x + 1)) % mod;
    div(&scr, 6);
    return scr;
}

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        ll n;
        scanf("%lld", &n);
        ll scr = sum_sqr(n);
        scr += 8 * sum_sqr((n - 1) / 2);
        if (n % 2 == 0) scr += n * (n - 1);
        scr %= mod;
        scr *= 2022;
        scr %= mod;
        printf("%lld\n", scr);
    }
}