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
constexpr int MOD = 1'000'000'007;
bool comp(pl &a, pl&b) {
    if (!a.nd && !b.nd)
     return 1;
    return a.st * b.nd < b.st * a.nd;
}
void solve() {
    int n;
    cin >> n;
    vector<pl>tab;
    for(int i = 1; i <= n; i++) {
        ll a, b, c;
        cin >> a >> b >> c;
        if (b < 0) {
            a = -a;
            b = -b;
        }
        tab.eb(a, b);
    }
    sort(all(tab), comp);
    vi nxt(n + 1, n);
    vi sum(n + 1, 0);
    for(int i = n - 2; i >= 0; i--) {
        if(tab[i].st * tab[i + 1].nd == tab[i + 1].st * tab[i].nd) {
            nxt[i] = nxt[i + 1];
        }
        else {
            nxt[i] = i + 1;
        }
        sum[i] = n - nxt[i];
    }
    vi sum2 = sum;
    for(int i = n - 2; i >= 0; i--) {
        sum2[i] = (sum2[i] + sum2[i + 1]) % MOD;
    }
    ll ans = 0;
    for(int i = 0; i < n; i++) {
        ans = (ans + sum2[nxt[i]]) % MOD;
    }
    cout << ans << '\n';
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