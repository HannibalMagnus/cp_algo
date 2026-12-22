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
#define maxn 100
typedef long long ll;
typedef long double ld;

int n;

ll query(int di, int dj) {
    string s;
    for (int i = 1; i < di; i++) s.push_back('D');
    for (int j = 1; j < dj; j++) s.push_back('P');
    if (di != n) s.push_back('D');
    for (int j = dj; j < n; j++) s.push_back('P');
    for (int i = di + 1; i < n; i++) s.push_back('D');
    cout << "? " << s << endl;
    ll res;
    cin >> res;
    return res;
}

ll diffs[maxn + 5][maxn + 5];
ll dp[maxn + 5][maxn + 5];
bool up[maxn + 5][maxn + 5];

void solve() {
    cin >> n;
    ll prev = query(n, 1);
    for (int i = n - 1; i >= 1; i--)
     for (int j = 2; j <= n; j++) {
        ll x = query(i, j);
        diffs[i][j] = x - prev + diffs[i + 1][j - 1];
        debug(i, j, diffs[i][j]);
        prev = x;
    }
    for (int i = 0; i <= n; i++) dp[i][0] = dp[0][i] = -inf;
    for (int i = 1; i <= n; i++)
     for (int j = 1; j <= n; j++) {
        if (i == 1 && j == 1) {
            dp[i][j] = 0;
            continue;
        }
        if (j == 1) up[i][j] = true;
        else if (i == 1) up[i][j] = false;
        else if (dp[i - 1][j] > dp[i][j - 1]) up[i][j] = true;
        else up[i][j] = false;
        dp[i][j] = diffs[i][j] + max(dp[i - 1][j], dp[i][j - 1]);
        debug(i, j, dp[i][j], up[i][j]);
    }
    string res;
    int i = n, j = n;
    while (!(i == 1 && j == 1)) {
        if (up[i][j]) {
            res.push_back('D');
            i--;
        } else {
            res.push_back('P');
            j--;
        }
    }
    reverse(all(res));
    cout << "! " << res << endl;
    return;
}

signed main() {
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
