#include <bits/stdc++.h>
using namespace std;
template<class A, class B>
ostream& operator<<(ostream& o, const pair<A, B>& p) {return o << '(' << p.first << ", " << p.second << ')';}
template<size_t Index = 0, typename... Types>
ostream& printTupleElements(ostream& o, const tuple<Types...>& t) {if constexpr (Index < sizeof...(Types)){if(Index > 0){o << ", ";}o << get<Index>(t);printTupleElements<Index + 1>(o, t);}return o;}
template<typename... Types>
ostream& operator<<(ostream& o, const tuple<Types...>& t){o << "(";printTupleElements(o, t);return o << ")";}
template<class T>
auto operator<<(ostream& o, const T& x) -> decltype(x.end(), o){o << '{';bool first = true;for (const auto& e : x){if (!first){o << ", ";}o << e;first = false;} return o << '}';}
#define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#define check(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define check(x) 
#endif
typedef long long ll;
#define pi pair<int, int>
#define pl pair<ll, ll>
#define st first
#define nd second
#define vi vector<int>
#define vll vector<ll>
#define eb emplace_back
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()
constexpr int base = (1 << 13);
constexpr int MOD = 1e9 + 7;
int dp[8010];
int tri[2 * base];
void upd(int l, int r, int x) {
    l += base;
    r += base;
    while(l <= r) {
        if(l & 1) {
            tri[l] = (tri[l] + x) % MOD;
        }
        if(!(r & 1)) {
            tri[r] = (tri[r] + x) % MOD;
        }
        l = (l + 1) / 2;
        r = (r - 1) / 2;
    }
}
int que(int v) {
    v += base;
    int ans = 0;
    while(v > 0) {
        ans = (ans + tri[v]) % MOD;
        v /= 2;
    }
    return ans;
}
void set_tree() {
    for(int i = 0; i < 2 * base; i++) {
        tri[i] = 0;
    }
}
void solve() {
    int n;
    cin >> n;
    string c;
    cin >> c;
    for(int i = 0; i < n; i++) {
        dp[i] = 1;
    }
    for(int i = 1; i < n; i++) {
        for(int j = 0; j < n; j++) {
            //dp[i][j] - na ile sposobow moge ulozyc pierwsze i pozycji by zostalo mi j wiekszych od ostatniej
            if(c[i - 1] == '>') {
                //po tej pozycji ma byc jakas wieksza
                upd(0, j - 1, dp[j]);
            }
            else {
                //po tej pozycji ma byc jakas mniejsza
                upd(j, n - i - 1, dp[j]);
            }
        }
        for(int j = 0; j < n; j++) {
            dp[j] = que(j);
        }
        set_tree();
    }
    cout << dp[0] << '\n';
}
int main() {
    fastio();
    int t;
    //cin >> t;
    t = 1;    
    while(t--) {
        solve();
    }
}