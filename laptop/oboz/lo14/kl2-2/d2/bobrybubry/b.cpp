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
#define asrt(x) if (!(x)) { cerr << "Assertion failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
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
#define maxn 100'000
typedef long long ll;
typedef long double ld;
typedef tuple<ll,int,int> tlii;

priority_queue <decrease(tlii)> pq;

int unifind[maxn + 5];
int find(int x) {return (x == unifind[x])? x : unifind[x] = find(unifind[x]);}
void uni(int a, int b) {unifind[find(a)] = find(b);}
void prep() {for (int i = 0; i < (int)arrsize(unifind); i++) unifind[i] = i;}

pair <ll, ll> arr[maxn + 5];
int color[maxn + 5];

ll adist(int i, int j) {
    int dx = arr[i].first - arr[j].first;
    int dy = arr[i].second - arr[j].second;
    return dx * dx + dy * dy;
}

ll colorize() {
    int first_free = 1;
    ll mn = llinf;
    while (!pq.empty()) {
        auto [dist, i, j] = pq.top();
        pq.pop();
        debug(dist, i, j);
        int ci = color[i], cj = color[j];
        if (color[i] && color[j]) {
            if (find(ci) == find(cj)) {
                mn = min(mn, dist);
                continue;
            }
            if ((ci + 1) / 2 == (cj + 1) / 2) continue;
            if (ci & 1) ci++;
            else ci--;
            uni(ci, cj);
            ci = color[i];
            if (cj & 1) cj++;
            else cj--;
            uni(ci, cj);
        } else if (color[i] || color[j]) {
            if (!color[i]) swap(i, j);
            ci = color[i];
            if (ci & 1) ci++;
            else ci--;
            color[j] = ci;
        } else {
            color[i] = first_free++;
            color[j] = first_free++;
        }
    }
    return mn;
}

void solve() {
    prep();
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        scanf("%lld%lld", &arr[i].first, &arr[i].second);
        for (int j = 1; j < i; j++) 
         pq.push({adist(i, j), i, j});
    }
    ll mn = colorize();
    for (int i = 1; i <= n; i++) debug(color[i], unifind[i]);
    vector <int> bobr, bubr;
    for (int i = 1; i <= n; i++) {
        assert(find(color[i]) == find(1) || find(color[i]) == find(2));
        if (find(color[i]) == find(1))
         bobr.push_back(i);
        else
         bubr.push_back(i);
    }
    printf("%lld\n", mn);
    printf("%ld\n", bobr.size());
    for (auto i: bobr) printf("%d ", i);
    printf("\n%ld\n", bubr.size());
    for (auto i: bubr) printf("%d ", i);
    printf("\n");
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
