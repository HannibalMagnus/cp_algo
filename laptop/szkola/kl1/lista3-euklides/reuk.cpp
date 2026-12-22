#include <iostream>
typedef long long ll;

using namespace std;

ll gcd(ll a, ll b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

ll gcde(ll a, ll b, ll *x, ll *y) {
    if (a == 0) {
        *x = 0;
        *y = 1;
        return b;
    }
    ll x1, y1;
    ll rec = gcde(b%a, a, &x1, &y1);
    *x = y1 - (b/a) * x1;
    *y = x1;
    return rec;
}

int main() {
    ll a, b, x, y, n;
    scanf("%lld%lld%lld", &a, &b, &n);
    if (a < b) swap(a, b);
    if (n % gcd(a, b) != 0) {
        printf("NIE\n");
        return 0;
    }
    gcde(a, b, &x, &y);
    ll m = n / gcd(a, b);
    x*=m, y *= m;
    ll g = y / a;
    if (y < 0) g--;
    y -= a * g;
    x += b * g;
    ll out = min(abs(x) + abs(y), abs(x + b) + abs(y - a));
    // printf("%lld %lld %lld\n", out, x, y);
    // printf("%lld %lld\n", x, y);
    printf("%lld\n", out);
}