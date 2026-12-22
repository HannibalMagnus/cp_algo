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
#define ntmod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define rev(x) x.rbegin(),x.rend()
#define decrease(x) x,vector<x>,greater<x>
#define bits(x) ((x==0)?0:32-__builtin_clz(x))
#define arrsize(x) (sizeof(x)/sizeof(x[0]))
#define maxn 100'000
#define int long long
typedef long long ll;
typedef long double ld;
inline int popcount(int x) {
    static int scr;
    scr = 0;
    while (x > 0) {
        scr += x & 1;
        x >>= 1;
    }
    return scr;
}

class mx_on_left {
    public:
    int mx_left[maxn + 5];
    private:
    int arr[maxn + 5];
    vector <int> is_here[maxn + 5];
    void clear(int x) {
        for (int i = x - 1; i >= mx_left[x]; i--) {
            for (int j = is_here[i].size() - 1; j >= 0; j--)
             if (is_here[i][j] == x) {
                swap(is_here[i][j], is_here[i].back());
                is_here[i].pop_back();
                break;
            }
        }
    }
    int update(int x) {
        clear(x);
        int x2 = x;
        while (arr[x2] >= arr[x]) is_here[--x2].push_back(x);
        return mx_left[x] = x2;
    }
    public:
    void set_val(int x, int val) {
        // vector <pii> res;
        arr[x] = val;
        auto v = is_here[x];
        for (auto i: v) update(i);
        update(x);
        // for (auto i: v) res.push_back({i, update(i)});
        // res.push_back({x, update(x)});
        // return res;
    }
};

mx_on_left L, R;
int arr[maxn + 5];

int query(int l, int r, int n) {
    int mx = 0;
    for (int i = l; i <= r; i++) {
        int r2 = min((n - R.mx_left[n - i + 1] + 1) - 1, r);
        int l2 = max(L.mx_left[i] + 1, l);
        int width = r2 - l2 + 1;
        // debug(violet, i, arr[i], width);
        mx = max(mx, width * arr[i]);
    }
    return mx;
}

void update(int x, int val, int n) {
    arr[x] = val;
    L.set_val(x, val);
    R.set_val(n - x + 1, val);
}

inline void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
        L.set_val(i, arr[i]);
    }
    for (int i = 1; i <= n; i++) R.set_val(i, arr[n - i + 1]);
    int q;
    cin >> q;
    while (q--) {
        int t, a, b;
        cin >> t >> a >> b;
        if (t == 1) cout << query(a, b, n) << "\n";
        else update(a, b, n);
    }
}

signed main() {
    asrt(maxn + 0 != 0);
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
