#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <map>
#include <assert.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/trie_policy.hpp>
//using namespace __gnu_pbds

using namespace std;

template<class A, class B>
ostream& operator<<(ostream& o, const pair<A, B>& p) {
    return o << '(' << p.first << ", " << p.second << ')';
}
template<class A, class B, class C>
ostream& operator<<(ostream& o, const tuple<A, B, C>& t) {
    return o << '(' << get<0>(t) << ", " << get<1>(t) << ", " << get<2>(t) << ')';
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
auto operator<<(ostream& o, const string& s) -> decltype(o) {
    for (const auto& e : s) {
        o << e;
    }
    return o;
}
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#define asrt(x) if (!(x)) { cerr << "Assertion failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define asrt(x)
#endif
#define pii pair<int,int>
#define inf 2'000'000'000
#define llinf 8'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define rev(x) x.rbegin(),x.rend()
#define decrease(x) x,vector<x>,greater<x>
#define maxn 1'000'000
typedef long long ll;
typedef long double ld;

template <int base>
class Tree {
    int T[base << 1];
    public:
    void update(int x, int val) {
        x += base;
        T[x] = val;
        while (x > 1) {
            x >>= 1;
            T[x] = max(T[2 * x], T[2 * x + 1]);
        }
    }
    int query(int a, int b) {
        a += base;
        b += base;
        int scr = T[a];
        while (a <= b) {
            scr = max({scr, T[a], T[b]});
            a = (a + 1) / 2;
            b = (b - 1) / 2;
        }
        return scr;
    }
};

map <int, int> scale;
void make_scale() {
    int i = 1;
    for (auto [key, val]: scale) scale[key] = i++;
}

vector <tuple <int, int, int> > times;
Tree <1 << 21> T;
int answers[maxn + 5];

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        int a, b;
        cin >> a >> b;
        scale[a] = a;
        scale[a + b] = a + b;
        times.push_back({-(b + a), a, i});
    }
    make_scale();
    debug(scale);
    sort(all(times));
    for (auto [b, a, i]: times) {
        a = scale[a];
        b = scale[-b];
        int scr = T.query(0, a) + 1;
        debug(a, b, i, scr);
        answers[i] = scr - 1;
        T.update(a, scr);
    }
    for (int i = 1; i <= n; i++) cout << answers[i] << " ";
    cout << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
