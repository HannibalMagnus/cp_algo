#include <bits/stdc++.h>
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
#define red "\x1b[38;2;255;75;75m"
#define blue "\x1b[38;2;75;75;255m"
#define green "\x1b[38;2;75;255;75m"
#define gray "\x1b[38;2;140;140;140m"
#define cyan "\x1b[38;2;75;255;255m"
#define yellow "\x1b[38;2;255;255;75m"
#define violet "\x1b[38;2;190;100;255m"
#define orange "\x1b[38;2;255;180;50m"
#define reset "\x1b[0m"
#define bold "\x1b[1m"
#define underline "\x1b[4m"
#define italic "\x1b[3m"
#define strikethrough "\x1b[9m"
#define invert "\x1b[7m"
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define deb(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << reset << "\n"
#define debug(c, x...) cerr << "[" #x "]: " << c, [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << reset << "\n"
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define deb(...)
#define debug(...)
#endif
#ifdef LOCAL
#define asrt(x) if (!(x)) { cerr << red << bold << "Assertion failed: " << reset << italic << #x << reset << " in line " << __LINE__ << endl; exit(1); }
#else
#define asrt(x)
#endif
#define pii pair<int,int>
#define inf 1'000'000'000
#define llinf 2'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define rev(x) x.rbegin(),x.rend()
#define decrease(x) x,vector<x>,greater<x>
#define bits(x) ((x==0)?0:32-__builtin_clz(x))
#define arrsize(x) (sizeof(x)/sizeof(x[0]))
#define maxn 300'000
#define int long long
typedef long long ll;
typedef long double ld;
int popcount(int x) {
    int scr = 0;
    while (x > 0) {
        scr += x & 1;
        x >>= 1;
    }
    return scr;
}

template <int _size>
class Tree {
    const int base = 1 << _size;
    int T[1 << base];
    public:
    int query(int l, int r) {
        static int scr;
        scr = -inf;
        l += base;
        r += base;
        while (l <= r) {
            scr = max({T[l], T[r], scr});
            l = (l + 1) >> 1;
            r = (r - 1) >> 1;
        }
    }
    void update(int x, int val) {
        scr = 0;
        x += base;
        T[x] = val;
        while (x > 1) {
            x >>= 1;
            T[x] = max(val, T[x]);
        }
        return scr;
    }
    void fill(int x) {
        for (int i = 0; i < (base << 1); i++) T[i] = x;
    }
};

int A[maxn + 5];
int R[maxn + 5];

pii index_range[maxn + 5];
inline void get_index_ranges(int n) {
    inline auto bs1 = [&](int x) {
        static int l, r;
        l = 1, r = n;
        while (l < r) {
            static int mid;
            mid = (l + r) / 2;
            if (A[mid] >= x) r = mid;
            else l = mid + 1;
        }
        return l;
    };
    inline auto bs2 = [&](int x) {
        static int l, r;
        l = 1, r = n;
        while (l < r) {
            static int mid;
            mid = (l + r + 1) / 2;
            if (A[mid] > x) r = mid - 1;
            else l = mid;
        }
        return l;
    };
    for (int i = 1; i <= n; i++)
     index_range[i] = {bs1(A[i] - R[i]), bs2(A[i] + R[i])};
}

Tree <20> mx_range, mn_range;
inline void get_effective_ranges(int n) {
    mn_range.fill(-inf);
    vector <pii> mn_order;
    for (int i = 1; i <= n; i++) mn_order.push_back({index_range[i].first, i});
    sort(all(mn_order));
    for (auto [base_left, i]: mn_order) {
        static int val;
        val = min(base_left, mn_range.query(index_range[i].first, index_range[i].second));
        mn_range.update(i, val);
    }
    
}

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> A[i] >> R[i];
    get_index_ranges(n);
}

signed main() {
    asrt(maxn + 0 != 0);
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
