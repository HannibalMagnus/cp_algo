#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <unordered_map>

using namespace std;

template<class A, class B>
ostream& operator<<(ostream& o, const pair<A, B>& p) {
    return o << '(' << p.first << ", " << p.second << ')';
}
template<class T>
auto operator<<(ostream& o, const T& x) -> decltype(x.end(), o) {
    o << '{';
    int i = 0;
    for (const auto& e : x) {
        o << (", ") + 2 * !i++ << e;
    }
    return o << '}';
}
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#define check(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define check(x)
#endif
#define pii pair<int,int>
#define inf 2'000'000'000
// #define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define all(x) x.begin(),x.end()
#define maxn
typedef long long ll;

ll gcd(ll a, ll b) {
    return __gcd(llabs(a), llabs(b));
}

ll pow(ll a, ll b) {
    if (b == 0) return 1;
    ll c = pow(a, b / 2);
    c = (c * c) % mod7;
    if (b & 1) return (c * a) % mod7;
    return c;
}

ll rev(ll x) {
    return pow(x, mod7 - 2);
}

ll newt(ll n, ll k) {
    ll scr = ll(n >= k);
    for (ll i = n; i > n - k; i--) {
        scr *= i;
        scr %= mod7;
    }
    for (ll i = 1; i <= k; i++) {
        scr *= rev(i);
        scr %= mod7;
    }
    return scr;
}

unordered_map<int, unordered_map<int, int> > parallel;

signed main() {
    ll n;
    scanf("%lld", &n);
    for (int i = 1; i <= (int)n; i++) {
        ll a, b, c;
        scanf("%lld%lld%lld", &a, &b, &c);
        if (a < 0 || (a == 0 && b < 0)) {
            a = -a;
            b = -b;
        }
        ll x = gcd(a, b);
        a /= x;
        b /= x;
        parallel[a][b]++;
    }
    ll scr = newt(n, 3);
    for (auto i: parallel) 
     for (auto j: i.second) {
        ll k = j.second;
        scr -= (newt(k, 2) * (n - k)) % mod7;
        scr -= newt(k, 3);
        scr = (scr + 2 * mod7) % mod7;
    }
    printf("%lld\n", scr % mod7);
}