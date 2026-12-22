#include <iostream>
typedef long long ll;

using namespace std;

const int mod = 1000000000;

ll mult(ll a, ll b) {
    ll la = a, lb = b;
    ll x = (la * lb) % mod;
    return x;
}

ll exp(ll a, ll b) {
    if (b == 0) {
        return 1;
    }
    ll c=exp(a, b / 2);
    if (b % 2 == 0) {
        return mult(c, c);
    }
    return mult(mult(c, c), a);
}

int main() {
    ll n, k, a = 1, b = 1, sum = 2;
    scanf("%lld%lld", &n, &k);
    while (--n) {
        a += b + 1;
        b = a - b - 1;
        sum += exp(a, k);
        a %= mod;
        b %= mod;
        sum %= mod;
    }
    int zeros = mod / 10;
    while (sum < zeros) {
        printf("0");
        zeros /= 10;
    }
    printf("%lld\n", sum);
}