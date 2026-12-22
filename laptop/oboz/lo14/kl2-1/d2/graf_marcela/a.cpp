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
#define asrt(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define asrt(x)
#endif
#define pii pair<int,int>
#define inf 2'000'000'000
#define llinf 8'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define maxn 100'000
typedef long long ll;
typedef long double ld;

int unifind[maxn + 5];
int mx[maxn + 5];
void generate(int n) {for (int i = 1; i <= n; i++) unifind[i] = i;}
int find(int x) {return (unifind[x] == x)? x : unifind[x] = find(unifind[x]);}
void uni(int a, int b) {
    mx[find(a)] = max(mx[find(a)], mx[find(b)]);
    unifind[find(b)] = find(a);
}

vector <int> g[maxn + 5];
vector <pii> weights;
vector <pii> to_delete;
bool v_deleted[maxn + 5];

void solve() {
    int n;
    scanf("%d", &n);
    if (n <= 1) {
        printf("0\n");
        return;
    }
    generate(n);
    for (int i = 1; i <= n; i++) {
        scanf("%d", &mx[i]);
        weights.push_back({mx[i], i});
    }
    sort(all(weights), greater<pii>());
    for (int i = 1; i < n; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    for (auto [val, v]: weights) {
        v_deleted[v] = true;
        for (auto i: g[v])
         if (!v_deleted[i])
         to_delete.push_back({v, i});
    }
    ll scr = 0;
    reverse(all(to_delete));
    for (auto [v1, v2]: to_delete) {
        scr += mx[find(v1)] + mx[find(v2)];
        uni(v1, v2);
    }
    printf("%lld\n", scr);
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //scanf("%d", &t);
    while (t--) solve();
}
