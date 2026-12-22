#include <iostream>
#include <chrono>
typedef long long ll;

using namespace std;

ll rand(ll a, ll b) {
    return a + rand() % (b - a + 1);
}

ll russianPeasant(ll a, ll b, ll mod) {
  ll scr = 0;
  while (b > 0) {
    if (b % 2 == 1)
      scr += a;
    a *= 2;
    b /= 2;
    a %= mod;
    b %= mod;
    scr %= mod;
  }
  return scr;
}

ll exp(ll a, ll b, ll mod) {
    if (b == 0) return 1;
    ll c = exp(a, b / 2, mod);
    if (b % 2 == 0) return russianPeasant(c, c, mod);
    return russianPeasant(russianPeasant(c, c, mod), a, mod);
}

ll p2(ll x) {
    ll scr = 0;
    while (x % 2 == 0) {
        x /= 2;
        scr++;
    }
    return scr;
}

bool ttry(ll a, ll d, ll n, ll s) {
     bool b = true;
    if (exp(a, d, n) == 1) b = false;
    for (ll r = 0; r < s; r++) if (exp(a, exp(2, r, n)*d, n) == n - 1) b = false;
    if (b) return false;
    return true;
}

bool muller_rabin(ll n) {
    ll s = p2(n-1);
    ll d = (n - 1) / exp(s, 2, n);
    bool b = true;
    for (ll a: {2, 3, 5, 7, 11, 13, 17, 19, 23}) {
        // bool b = true;
        // if (exp(a, d, n) == 1) b = false;
        // for (ll r = 0; r < s; r++) if (exp(a, exp(2, r, n)*d, n) == n - 1) b = false;
        // if (b) return false;
        b = ttry(a, d, n, s) && b;
    }
    return b;
}

int main() {
    srand(chrono::high_resolution_clock::now().time_since_epoch().count());
    ll n;
    scanf("%lld", &n);
    printf("%d\n", muller_rabin(n));
}