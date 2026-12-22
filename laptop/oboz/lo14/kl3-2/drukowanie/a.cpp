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
#define violet "\x1b[38;2;155;30;255m"
#define reset "\x1b[0m"
#define bold "\x1b[1m"
#define underline "\x1b[4m"
#define italic "\x1b[3m"
#define strikethrough "\x1b[9m"
#define invert "\x1b[7m"
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(y, x...) cerr << "[" #y << ", " #x "]: " << y, [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << reset << "\n"
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#endif
#ifdef LOCAL
#define asrt(x) if (!(x)) { cerr << red << bold << "Assertion failed: " << reset << italic << #x << reset << " in line " << __LINE__ << endl; exit(1); }
#else
#define asrt(x)
#endif
#define int long long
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
#define maxn 200'000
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

template <int base>
class Tree {
    ll T[base << 1];
    public:
    void update(int x, int val) {
        x += base;
        T[x] = val;
        while (x >>= 1) {
            T[x] = T[x << 1] + T[x << 1 | 1];
        }
    }
    ll query(int l, int r) {
        l += base;
        r += base;
        ll res = 0;
        while (l <= r) {
            if (l & 1) res += T[l++];
            if (!(r & 1)) res += T[r--];
            l >>= 1;
            r >>= 1;
        }
        return res;
    }
};
template <int base>
class Tree2 {
    pii T[base << 1];
    int time;
    public:
    Tree2() {time = 0;}
    int query(int x) {
        x += base;
        pii res = {0, 0};
        while (x) {
            res = max(T[x], res);
            x >>= 1;
        }
        return res.second;
    }
    void update(int l, int r, int val) {
        l += base;
        r += base;
        time++;
        while (l <= r) {
            if (l & 1) T[l++] = {time, val};
            if (!(r & 1)) T[r--] = {time, val};
            l >>= 1;
            r >>= 1;
        }
    }
};

Tree <1 << 20> T_sum;
Tree2 <1 << 20> T_last, T_first;

ll diff_const = 0;
ll mult_const = 0;

priority_queue <decrease(pii)> pq;

int arr[maxn + 5];

ll mult_change(int n) {
    return n * (n - 1) / 2;
}

ll diff_change(int i, int _size) {
    return T_sum.query(i, i + _size - 1) - arr[i] * _size;
}

void update(int x, int n) {
    while (!pq.empty()) {
        auto [min_x, i] = pq.top();
        debug(blue, min_x, i);
        if (min_x > x) break;
        pq.pop();
        if (T_first.query(i) != i) continue;
        int end1 = T_last.query(i);
        int size1 = end1 - i + 1;
        int end2 = T_last.query(end1 + 1);
        int size2 = end2 - end1;
        debug(violet, i, end1, end1 + 1, end2);
        mult_const += mult_change(size1 + size2) - mult_change(size1) - mult_change(size2);
        diff_const += diff_change(i, size1 + size2) - diff_change(i, size1) - diff_change(end1 + 1, size2);
        T_last.update(i, end2, end2);
        T_first.update(i, end2, i);
        if (end2 < n) {
            pii to_add = {(arr[end2 + 1] - arr[i] + (size1 + size2 - 1)) / (size1 + size2), i};
            debug(green, to_add);
            pq.push({to_add});
        }
    }
}

vector <pair <ll, int> > queries;
ll q[maxn + 5];

void solve() {
    int n, m;
    cin >> n >> m;
    arr[0] = 0;
    for (int i = 0; i <= n; i++) {
        if (i > 0) cin >> arr[i];
        T_sum.update(i, arr[i]);
        T_last.update(i, i, i);
        T_first.update(i, i, i);
    }
    for (int i = 0; i < n; i++)
     pq.push({arr[i + 1] - arr[i], i});
    for (int i = 1; i <= m; i++) {
        ll t;
        cin >> t;
        queries.push_back({t, i});
    }
    sort(all(queries));
    for (auto [t, i] : queries) {
        debug(yellow, t, i);
        update(t, n);
        debug(cyan, mult_const, diff_const);
        q[i] = mult_const * t - diff_const;
    }
    for (int i = 1; i <= m; i++) cout << q[i] << "\n";
}

signed main() {
    if (maxn + 0 == 0) {
        cerr << "WARNING - maxn is undefined\n";
        cin.get();
    }
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
