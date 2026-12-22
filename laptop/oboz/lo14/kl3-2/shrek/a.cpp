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
Tree <1 << 20> T;
int arr[maxn + 5];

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

int pointer[30][maxn + 5];
void make_pointers() {
    for (int j = 1; j < 25; j++)
     for (int i = 1; i <= n + 1; i++)
     pointer[j][i] = pointer[j - 1][pointer[j - 1][i]];
}

pii find(int start, int end) {
    int scr = 0;
    for (int j = 23; j >= 0; j--)
     if (pointer[j][start] <= end) {
        scr += 1 << j;
        start = pointer[j][start];
    }
    start = pointer[0][start];
    return {scr + 1, start};
}

vector <pii> intervals[maxn + 5];

int subsolve(int good) {
    auto v = antiset(intervals[good]);
    int prev_r = 0;
    int scr = 0;
    for (auto [l, r]: v) {
        l = max(l, prev_r);
        if (l > r) continue;
        auto [cost, new_r] = find(l, r);
        if (new_r <= r) return inf;
        scr += cost;
        prev_r = new_r;
    }
    return scr;
}

void solve() {
    cin >> n;
    int ind = 0;
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
        if (arr[i] != arr[i - 1]) {
            intervals[arr[i - 1]].push_back({ind, i - 1});
            ind = i;
        }
    }
    intervals[arr[n]].push_back({ind, n});
    int m;
    cin >> m;
    while (m--) {
        int l, r;
        cin >> l >> r;
        T.update(l, r, r + 1);
    }
    for (int i = 1; i <= n; i++) pointer[0][i] = max(T.query(i), i);
    pointer[0][n + 1] = n + 1;
    make_pointers();
    int mn = inf;
    for (int i = 1; i <= n; i++) mn = min(mn, subsolve(i));
    if (mn == inf) cout << "-1\n";
    else cout << mn << '\n';
    return;
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
