#include <iostream>
#include <queue>
#include <unordered_map>
#include <algorithm>
#include <vector>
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
#define maxn 3'000
#define int long long
#define vll vector<ll>
#define V vector
#define FOR(i,a,b) for(int i =(a); i <= b; i++)
#define REP(i,k)  FOR(i,0,(k)-1)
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

ll llmul ( ll a , ll b , ll m) {
    return ll ( __int128_t (a) * b % m);
}
ll llpowi ( ll a , ll n , ll m) {
    for ( ll ret = 1;; n /= 2) {
        if (n == 0)
        return ret ;
        if (n % 2)
        ret = llmul ( ret , a , m);
        a = llmul (a , a , m);
    }
}
bool miller_rabin ( ll n) {
    if (n < 2) return false;
    int r = 0;
    ll d = n - 1;
    while (d % 2 == 0) d /= 2, r ++;
    for ( int a : {2, 325, 9375, 28178, 450775, 9780504, 1795265022}) {
        if (a % n == 0) continue ;
        ll x = llpowi (a , d , n);
        if (x == 1 || x == n - 1)
        continue ;
        bool composite = true ;
        REP (i , r - 1) {
            x = llmul (x , x , n);
            if (x == n - 1) {
            composite = false ;
            break ;
            }
        }
        if ( composite ) return false ;
    }
    return true ;
}

ll rho_pollard(ll n) {
    if (n % 2 == 0) return 2;
    for (ll i = 1;; i++) {
        auto f = [&]( ll x) { return ( llmul (x , x , n) + i) %n; };
        ll x = 2, y = f(x), p;
        while (( p = __gcd (n - x + y , n)) == 1)
        x = f(x) , y = f(f(y));
        if (p != n) return p;
    }
}
vll factor(ll n) {
    if (n == 1) return {};
    if ( miller_rabin (n)) return {n};
    ll x = rho_pollard(n);
    auto l = factor(x), r = factor(n / x);
    l.insert(l.end(), r.begin(), r.end());
    return l;
}

int arr[maxn + 5];

unordered_map <int, vector <int> > mp;

bool has_edge[maxn + 5][maxn + 5];
vector <pii> edges;
vector <int> G[maxn + 5];
void add_edge(int a, int b) {
    if (!has_edge[a][b]) {
        has_edge[a][b] = 1;
        edges.push_back({a, b});
        G[a].push_back(b);
    }
}

vector <int> bfs(int x, int n) {
    queue <int> q;
    q.push(x);
    // vector <bool> visited(n + 1, false);
    vector <int> prev(n + 1, 0);
    prev[x] = -1;
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        for (int i: G[v]) {
            if (prev[i] == 0) {
                // if (i == x) {
                //     if (!prev[x] = i)
                // } else {
                    q.push(i);
                    prev[i] = v;
                // }
            } else {
                if (prev[v] != i) {
                    vector <int> res;
                    while (v != -1) {
                        res.push_back(v);
                        v = prev[v];
                    }
                    while (i != x) {
                        res.push_back(i);
                        i = prev[i];
                    }
                    return res;
                }
            }
        }
    }
    return (vector <int>){};
}

inline void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
        auto v = factor(arr[i]);
        debug(green, arr[i], v);
        for (auto p: v) {
            if (mp[p].size() == 0 || mp[p].back() != i) mp[p].push_back(i);
            if (mp[p].size() >= 3) {
                cout << "3\n";
                cout << mp[p][0] << " " << mp[p][1] << " " << mp[p][2] << "\n";
                exit(0);
            }
        }
    }
    for (auto [key, val]: mp) {
        if (val.size() == 2) {
            int a = val[0], b = val[1];
            add_edge(a, b);
            add_edge(b, a);
        }
    }
    int mn = inf;
    vector <int> res;
    for (int i = 1; i <= n; i++) {
        auto v = bfs(i, n);
        if (v.size() > 0 && (int)v.size() < mn) {
            mn = v.size();
            res = v;
        }
    }
    if (res.size() == 0) {
        cout << "-1\n";
        return;
    }
    cout << mn << "\n";
    for (int i: res) cout << i << " ";
    cout << "\n";
}

signed main() {
    // asrt(maxn + 0 != 0);
    // if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
