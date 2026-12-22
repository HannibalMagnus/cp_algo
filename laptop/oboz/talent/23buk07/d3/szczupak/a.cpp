#include <iostream>

using namespace std;

template<class A, class B>
ostream& operator<<(ostream& o, const pair<A, B>& p) {
    return o << '(' << p.first << ", " << p.second << ')';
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
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#define check(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define check(x)
#endif
#define pii pair<int,int>
#define maxn 18
#define mod 998244353
typedef long long ll;

ll pow(ll a, ll b) {
    if (b == 0) return 1;
    ll c = pow(a, b / 2);
    c *= c;
    c %= mod;
    if (b & 1) c = (c * a) % mod;
    return c;
}

ll mod_rev(ll x) {
    ll y = pow(x, mod - 2);
    return y;

}

ll conv(string s) {
    ll a = 0, b = 0;
    int i = 0;
    while(s[i] != '/') {
        a *= 10;
        a += s[i] - '0';
        i++;
    }
    for (int j = i + 1; j < (int)s.size(); j++) {
        b *= 10;
        b += s[j] - '0';
    }
    ll c = (a * mod_rev(b)) % mod;
    // debug(a, b, mod_rev(b), c);
    return c;
}

ll matrix[maxn + 2][maxn + 2];
ll dp[(1 << maxn) + 5];

void propagate_dp(int mask, int n) {
    for (int i = 0; i < n; i++)
     if (mask & (1 << i))
     for (int j = i + 1; j < n; j++)
     if (i != j)
     if (mask & (1 << j)) {
        debug(mask, i, j);
        dp[mask ^ (1 << j)] += dp[mask] * matrix[i][j];
        dp[mask ^ (1 << j)] %= mod;
        dp[mask ^ (1 << i)] += dp[mask] * matrix[j][i];
        dp[mask ^ (1 << i)] %= mod;
    }
}

signed main() {
    int n;
    scanf("%d", &n);
    for(int i = 0; i < n; i++)
     for (int j = 0; j < n; j++) {
        string s;
        cin >> s;
        matrix[i][j] = conv(s);
        debug(i, j, matrix[i][j]);
    }

    dp[(1 << n) - 1] = 1;
    for (int i = (1 << n) - 1; i > 0; i--) {
        debug(i, dp[i]);
        propagate_dp(i, n);
    }

    ll sum = 0;
    for (int i = 0; i < n; i++)
      sum += dp[1 << i];
    sum %= mod;
    for (int i = 0; i < n; i++)
     printf("%lld\n", (dp[1 << i] * mod_rev(sum)) % mod);
}
