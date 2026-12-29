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
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define rev(x) x.rbegin(),x.rend()
#define decrease(x) x,vector<x>,greater<x>
#define bits(x) ((x==0)?0:32-__builtin_clz(x))
#define arrsize(x) (sizeof(x)/sizeof(x[0]))
#define maxn 1'000
#define int long long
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

int queries = 0;
vector <int> q;
bool asked[maxn + 5];
int query() {
    queries++;
    // assert(queries <= 12);
    // debug(green, q);
    vector <int> q2;
    for (auto i: q)
     if (!asked[i]) {
        asked[i] = 1;
        q2.push_back(i);
    }
    cout << "? " << q2.size();
    for (int i: q2) cout << " " << i;
    cout << endl;
    for (auto i: q) {
        asked[i] = 0;
        // debug(violet, i, asked[i]);
    }
    q.clear();
    static int x;
    cin >> x;
    return x;
}

vector <int> G[maxn + 5];
vector <int> children[maxn + 5];
int parent[maxn + 5];

vector <int> pre_order;
void root(int v, int f = 0) {
    pre_order.push_back(v);
    parent[v] = f;
    children[f].push_back(v);
    for (int i: G[v])
     if (i != f)
     root(i, v);
}

bool check(int l, int r, int mx) {
    // q.push_back(1);
    for (int i = l; i <= r; i++) {
        q.push_back(pre_order[i]);
        q.push_back(parent[pre_order[i]]);
    }
    return query() == mx;
}

int bs(int n, int mx) {
    int l = 1, r = n - 1;
    while (l < r) {
        static int mid;
        mid = (l + r) / 2;
        if (check(l, mid, mx)) r = mid;
        else l = mid + 1;
    }
    return l;
}

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        G[a].push_back(b);
        G[b].push_back(a);
    }
    root(1);
    // debug(green, pre_order);
    // assert(pre_order.size() == n);
    // assert(pre_order[0] == 1);
    // for (int i = 1; i < n; i++)
    //  for (int j = 0; j < i; j++)
    //  assert(pre_order[i] != pre_order[j]);
    for (int i = 1; i <= n; i++) q.push_back(i);
    int mx = query();
    int v = pre_order[bs(n, mx)];
    cout << "! " << v << " " << parent[v] << endl;
}

signed main() {
    // asrt(maxn + 0 != 0);
    // if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
