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
#define maxn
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

const int base = 1 << 20;
class Tree {
    pii T[base << 1];
    int lz[base << 1];
    void lazy(int v) {
        T[v].first += lz[v];
        if (v < base) {
            lz[2 * v] += lz[v];
            lz[2 * v + 1] += lz[v];
        }
        lz[v] = 0;
    }

    int a, b, c;

    pii upd(int v = 1, int l = 0, int r = base - 1) {
        lazy(v);
        if (a <= l && r <= b) {
            lz[v] = c;
            lazy(v);
            return T[v];
        } else if (r < a || b < l) {
            return T[v];
        }
        int mid = (l + r) / 2;
        return T[v] = min(upd( 2 * v, l, mid), upd(2 * v + 1, mid + 1, r));
    }
    pii que(int v = 1, int l = 0, int r = base - 1) {
        lazy(v);
        if (a <= l && r <= b) return T[v];
        else if (r < a || b < l) return {inf, inf};
        int mid = (l + r) / 2;
        return min(que(2 * v, l, mid), que(2 * v + 1, mid + 1, r));
    }
    void ini(int l, int r) {
         for (int i = l; i <= r; i++) {
            if (r < base) T[i] = min(T[2 * i], T[2 * i + 1]);
            lz[i] = 0;
        }
        if (l > 1) ini(l / 2, r / 2);
    }

public:
    void update(int l, int r, int val) {
        a = l; b = r; c = val;
        upd();
    }
    pii query(int l, int r) {
        a = l; b = r;
        return que();
    }
    void init(int n) {
        for (int i = 1; i <= n; i++) T[i + base] = {i, i};
        ini(base, (n + base));
    }
};

Tree T;

void solve() {
    int n;
    cin >> n;
    T.init(n);
    int total_hp = 0;
    int useless_sum = 0;
    int final_size = 0;
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        debug(cyan, x);
        total_hp += x;
        T.update(x, n, -1);
        auto [val, ind] = T.query(1, n);
        debug(violet, val, ind);
        if (val < 0) {
            useless_sum += ind;
            T.update(ind, n, 1);
        } else {
            final_size++;
        }
        debug(green, total_hp, useless_sum, final_size);
        cout << total_hp - useless_sum - final_size * (final_size + 1) / 2 << " ";
    }
    cout << "\n";
}

signed main() {
    // asrt(maxn + 0 != 0);
    // if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    cin >> t;
    while (t--) solve();
}
