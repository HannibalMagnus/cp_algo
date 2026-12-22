#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <unordered_map>
#include <assert.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/trie_policy.hpp>
//using namespace __gnu_pbds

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
#define asrt(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define asrt(x)
#endif
#define pii pair<int,int>
#define inf 2'000'000'000
#define llinf 8'000'000'000'000'000'000
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define maxn 10'000
typedef long long ll;
typedef long double ld;

ll pow(ll a, ll b, ll mod) {
    if (b == 0) return 1;
    ll c = pow(a, b / 2, mod);
    c = (c * c) % mod;
    return (c * (b & 1)? a: 1) % mod;
}

ll gcd(ll a, ll b) {return (b == 0)? a : gcd(b, a % b);}

ll combine(ll a1, ll m1, ll a2, ll m2) {
    if (!gcd(m1, m2) == 1) {
        
    }
    ll m = m1 * m2 / gcd(m1, m2);
    ll a = a1 * (m2 * pow(m2, m1 - 2, m1)) % m;
    a %= m;
    ll b = a2 * (m1 * pow(m1, m2 - 2, m2)) % m;
    b %= m;
    return (a * b) % m;
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        int x;
        scanf("%d", &x);
        arr[x] = i % n;
    }
    int a = arr[1];
    int m = n;
    was[arr[1]] = true;
    for (int i = 2; i <= n; i++) compute(arr[i], a, m);
    return 0;
}