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
#define maxn 200'000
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
            T[x] = T[x << 1] + T[x << 1 | 1];
        }
    }
    int query(int l, int r) {
        l += base;
        r += base;
        int res = 0;
        while (l <= r) {
            if (l & 1) res += T[l];
            if (!(r & 1)) res += T[r];
            l = (l + 1) >> 1;
            r = (r - 1) >> 1;
        }
        return res;
    }
};

Tree <1<< 20> T;

vector <int> lis(vector <int> v) {
    int n = v.size();
    vector <int> dp(n);
    for (int i = 0; i < n; i++) T.update(i, 0);
    vector <pii> vals;
    for (int i = 0; i < n; i++) vals.push_back({v[i], i});
    sort(all(vals));
    for (auto [val, i]: vals) {
        int x = T.query(0, i - 1) + 1;
        dp[i] = x;
        T.update(i, x);
    }
    return dp;
}

int arr[maxn + 5];

ll solve_for_sub(int l, int r) {
    if (r - l + 1 < 3) return 0;
    ll scr = 0;
    int mxi = r;
    for (int i = l; i <= r; i++) 
     if (arr[i] > arr[mxi])
     mxi = i;
    vector <int> vl;
    for (int i = l; i < mxi; i++) vl.push_back(arr[i]);
    vector <int> vr;
    for (int i = mxi + 1; i <= r; i++) vr.push_back(-arr[i]);
    vr = {rev(vr)};
    scr = solve_for_sub(l, mxi - 1) + solve_for_sub(mxi + 1, r);
    scr %= mod7;
    debug(l, r, mxi);
    debug(scr, vl, vr);
    auto dp1 = lis(vl);
    auto dp2 = lis(vr);
    dp2 = {rev(dp2)};
    debug(dp1, dp2);
    vector <pii> val1, val2;
    for (int i = 0; i < (int)dp1.size(); i++) val1.push_back({arr[i + l], dp1[i]});
    val1.push_back({0, 0});
    val1.push_back({inf, 0});
    for (int i = 0; i < (int)dp2.size(); i++) val2.push_back({arr[i + mxi + 1], dp2[i]});
    sort(all(val1));
    sort(all(val2));
    int tail = 0;
    int sum = 0;
    for (int i = 0; i < (int)val2.size(); i++) {
        while (val1[tail].first < val2[i].first) {
            sum += val1[tail].second;
            tail++;
        }
        scr = (scr + sum * val2[i].second) % mod7;
    }
    return scr;
}

void solve() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++)
    cin >> arr[i];
    cout << solve_for_sub(0, n - 1) << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
