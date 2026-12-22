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

template <int base>
class Tree{
    int T[base << 1];
    public:
    void update(int l, int r, int val) {
        l += base;
        r += base;
        while (l <= r) {
            T[l] = max(T[l], val);
            T[r] = max(T[r], val);
            l = (l + 1) >> 1;
            r = (r - 1) >> 1;
        }
    }
    int query(int x) {
        x += base;
        int scr = 0;
        while (x) {
            scr = max(scr, T[x]);
            x >>= 1;
        }
        return scr;
    }
};

int n;
int arr[maxn + 5];
vector <pii> operations;
Tree <1 << 20> T;

int nxt[maxn + 5];

int get_scr(int good) {
    debug(good);
    nxt[n + 1] = n + 1;
    for (int i = n; i > 0; i--) {
        if (arr[i] != good) nxt[i] = i;
        else nxt[i] = nxt[i + 1];
    }
    int scr = 0;
    int start = nxt[1];
    int ind = 0;
    while (start <= n) {
        // debug(start);
        int mx_end = 0;
        if (ind == (int)operations.size()) {
            asrt(false);
            return inf;
        }
        while (operations[ind].first <= start) {
            mx_end = max(mx_end, operations[ind].second);
            ind++;
            if (ind == (int)operations.size()) break;
        }
        if (mx_end == 0) {
            asrt(false);
            return inf;
        }
        start = nxt[mx_end + 1];
        scr++;
    }
    debug(good, scr);
    return scr;
}


// ============================= solution for m<=18 =============================================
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
// ============================= solution for m<=18 =============================================

void solve_small_m(int m) {
    for (int i = 1; i <= n; i++) {
        Tmn.update(i, -arr[i]);
        Tmx.update(i, arr[i]);
    }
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

void solve() {
    int m, mx_a = 0;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
        mx_a = max(mx_a, arr[i]);
    }
    cin >> m;
    if (m <= 18) {
        solve_small_m(m);
        return;
    }
    for (int i = 1; i <= m; i++) {
        int l, r;
        cin >> l >> r;
        operations.push_back({l, r});
        T.update(l, r, 1);
    }
    sort(all(operations));
    int leftover = 0;
    for (int i = 1; i <= n; i++)
     if (!T.query(i)) {
        debug(i, leftover, arr[i]);
        if (leftover == 0) leftover = arr[i];
        else if (leftover != arr[i]) {
            cout << "-1\n";
            return;
        }
    }
    int scr = inf;
    if (leftover == 0)
     for (int i = 1; i <= mx_a; i++)
     scr = min(scr, get_scr(i));
    else scr = get_scr(leftover);
    cout << scr << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
