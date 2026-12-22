#include <iostream>
#define ll long long

using namespace std;

ll mod = 1000000007;
ll fact[1000006];
ll rev[100005];

ll exp(ll a, ll b) {
    if (b == 0) {
        return 1;
    }
    if (b == 1) {
        return a % mod;
    }
    ll c=exp(a, b / 2);
    if (b % 2 == 0) {
        return (c * c) % mod;
    }
    return (((c * c) % mod) * a) % mod;
}

ll newt(ll a, ll b) {
    return (((fact[a] * rev[b]) % mod) * rev[a - b]) % mod;
}

int main() {
    ll n;
    cin >> n;
    if (n == 1) {
        cout << 1;
        return 0;
    }
    fact[0] = 1;
    for (int i = 1; i < 1000006; i++) {
        fact[i] = (fact[i - 1] * i) % mod;
    }
    for (int i = 0; i < 100000; i++) {
        rev[i] = exp(fact[i], mod - 2);
    }
    ll scr = 0;
    // for (int d = 0; d < n; d++) {
    //     scr += ((n - d) * newt(n + d - 1, d)) % mod;
    // }
    for (ll i = 0; i < n; i++) {
        scr += ((n - i) * newt(n + i - 2, n - 2)) % mod;
    }
    cout << 2 * scr - n;
}