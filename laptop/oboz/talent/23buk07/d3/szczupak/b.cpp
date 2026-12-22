#include <iostream>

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
#define mod 998244353
#define pii pair<int,int>
typedef long long ll;

ll pow(ll a, ll b) {
    if (b == 0) return 1;
    ll c = pow(a, b / 2);
    c *= c;
    c %= mod;
    if (b & 1) c = (c * a) % mod;
    return c;
}

signed main() {
    int n;
    scanf("%d", &n);
    ll scr = pow(n, 998244351);
    for (int i = 0; i < n; i++) {
        printf("%lld\n", scr);
    }
}
