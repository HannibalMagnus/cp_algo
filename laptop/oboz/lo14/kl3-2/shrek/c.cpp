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
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#endif
#ifdef LOCAL
#define asrt(x) if (!(x)) { cerr << "Assertion failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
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
#define maxn 500'000
typedef long long ll;
typedef long double ld;

// template <int base>
// class Tree {
//     int T[base << 1];
//     int T2[base << 1];
//     int lz[base << 1];
//     int lz2[base << 1];
//     void lazy(int v, int length) {
//         if (lz[v] == 0) return;
//         T[v] += lz[v] * length;
//         if (v < base) {
//             lz[v * 2] = lz[v];
//             lz[v * 2 + 1] = lz[v];
//         }
//         lz[v] = 0;
//     }
//     void lazy2(int v, int length) {
//         if (lz2[v] == 0) return;
//         T2[v] += lz2[v] * length;
//         if (v < base) {
//             lz2[v * 2] = lz2[v];
//             lz2[v * 2 + 1] = lz2[v];
//         }
//         lz2[v] = 0;
//     }
//     int a, b, c;
//     int upd(int v = 1, int l = 0, int r = base - 1) {
//         lazy(v, r - l + 1);
//         if (r < a || l > b) return max(T[v], T2[v]);
//         if (a <= l && r <= b) {
//             lz[v] = c;
//             lazy(v, r - l + 1);
//             return max(T[v], T2[v]);
//         }
//         int mid = (l + r) / 2;
//         return T[v] = max(upd(2 * v, l, mid), T2[2 * v]) + max(upd(2 * v + 1, mid + 1, r), T2[2 * v + 1]);
//     }
//     int upd2(int v = 1, int l = 0, int r = base - 1) {
//         lazy2(v, r - l + 1);
//         if (r < a || l > b) return T2[v];
//         if (a <= l && r <= b) {
//             lz2[v] = c;
//             lazy2(v, r - l + 1);
//             return T2[v];
//         }
//         int mid = (l + r) / 2;
//         return T2[v] = upd2(2 * v, l, mid) + upd2(2 * v + 1, mid + 1, r);
//     }
//     int que(int v = 1, int l = 0, int r = base - 1) {
//         lazy(v, r - l + 1);
//         if (r < a || l > b) return 0;
//         if (a <= l && r <= b) return max(T[v], T2[v]);
//         int mid = (l + r) / 2;
//         return que(2 * v, l, mid) + que(2 * v + 1, mid + 1, r);
//     }
//     public:
//     void update(int left, int right, int value) {
//         a = left, b = right, c = value;
//         upd();
//     }
//     void permanent_update(int left, int right, int value) {
//         a = left, b = right, c = value;
//         upd2();
//     }
//     int query(int left, int right) {
//         a = left, b = right;
//         return que();
//     }
// };

int popcount(int x) {
    int scr = 0;
    while (x > 0) {
        scr += x & 1;
        x >>= 1;
    }
    return scr;
}

template <int base>
class Tree2 {
    int T[base << 1];
    public:
    void update(int x, int val) {
        x += base;
        T[x] = val;
        while (x >>= 1) {
            T[x] = max(T[x << 1], T[x << 1 | 1]);
        }
    }
    int query(int l, int r) {
        int res = -inf;
        l += base;
        r += base;
        while (l <= r) {
            if (l & 1) res = max(res, T[l]);
            if (!(r & 1)) res = max(res, T[r]);
            l = (l + 1) >> 1;
            r = (r - 1) >> 1;
        }
        return res;
    }
};

int n;

vector <pii> merge(vector <pii> v) {
    sort(all(v));
    vector <pii> res;
    int start = -1, end = -1;
    for (auto [l, r]: v) {
        if (l <= end) end = max(r, end);
        else {
            if (start!= -1) res.push_back({start, end});
            start = l;
            end = r;
        }
    }
    if (start != -1) res.push_back({start, end});
    return res;
}

vector <pii> antiset(vector <pii> v) {
    v = merge(v);
    vector <pii> res = {{1, n}};
    for (auto [l, r]: v) {
        auto [l2, r2] = res.back();
        res.pop_back();
        if (l2 < l) res.push_back({l2, l - 1});
        if (r < r2) res.push_back({r + 1, r2});
    }
    return res;
}

Tree2 <1 << 20> Tmn, Tmx;

vector <pii> operations;

bool check(vector <pii> v) {
    int mn = inf;
    int mx = -inf;
    v = antiset(v);
    debug(v);
    for (auto [l, r]: v) {
        mn = min(mn, -Tmn.query(l, r));
        mx = max(mx, Tmx.query(l, r));
        debug(l, r, mn, mx);
    }
    return mn == mx;
}

bool check_for_mask(int mask) {
    int m = operations.size();
    debug(mask);
    vector <pii> v;
    for (int i = 0; i < m; i++)
     if ((mask >> i) & 1)
     v.push_back(operations[i]);
    return check(v);
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        Tmn.update(i, -x);
        Tmx.update(i, x);
    }
    int m;
    cin >> m;
    for (int i = 0; i < m; i++) {
        int l, r;
        cin >> l >> r;
        operations.push_back({l, r});
    }
    int mn = inf;
    for (int i = 0; i < (1 << m); i++)
     if (check_for_mask(i))
     mn = min(mn, popcount(i));
    if (mn == inf) cout << "-1\n";
    else cout << mn << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
