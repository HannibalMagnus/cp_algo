#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <bitset>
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
#define decrease(x) x,vector<x>,greater<x>
#define maxn 5
typedef long long ll;
typedef long double ld;

int n, k;
bitset <maxn + 5> g[maxn + 5]; //macierz sąsiedztwa, ale niektóre krawędzie mogą być zapomniane
int degree[maxn + 5]; //stopień wierzchołka (spośród wierzchołków które pamięta)

//sprawiam, że wszyscy moi sąsiedzie których pamiętam o mnie zapominają O(n)
void remove_edges(int v) {
    for (int i = 1; i <= n; i++) {
        degree[i] -= g[i][v];
        g[i][v] = 0;
    }
}

//przypominam o sobie wszystkim moim sąsiadom, o których ja pamiętam O(n)
void add_edges(int v) {
    for (int i = 1; i <= n; i++)
     if (g[v][i]) {
        g[i][v] = 1;
        degree[i]++;
    }
}

//rozwiązanie, gdy maksymalny stopień <= 2 O(n)
int simple_solve(bitset <maxn + 5> &nodes_left) {
    bitset <maxn + 5> visited;
    visited &= 0;
    //zwraca liczbe wierzcołków, +1 gdy jest cykl O(rozmiar spójnej)
    auto cost_dfs = [&](int v, int prev, auto& cost_dfs_ref) {
        visited[v] = true;
        for (int i = 1; i <= n; i++)
         if(i != prev) {
            if (visited[g[v][i]]) return 1;
            else return cost_dfs_ref(i, v, cost_dfs_ref) + 1;
        }
        return 0;
    };
    //koszt pokrycia spójnej
    auto cost = [&](int v) {
        if (visited[v] || !nodes_left[v]) return 0;
        else return (cost_dfs(v, -1, cost_dfs)) / 2;
    };
    int scr = 0;
    for (int i = 1; i <= n; i++) scr += cost(i);
    return scr;
}

//główny back_track
int back_track(bitset <maxn + 5> nodes_left, int depth = 0) {
    if (depth > k) return inf;
    if (nodes_left.none()) return 0;
    //znajduje wierzcholek o maks stopniu o(n)
    pii mx = {-inf, -inf};
    for (int i = 1; i <= n; i++)
     if (nodes_left[i])
     mx = max(mx, {degree[i], i});
    auto [mx_deg, mxi] = mx;
    if (mx_deg <= 2) return simple_solve(nodes_left);
    int mn = inf;
    //wywoluje backtrack, biorąc wierzchołek mxi
    remove_edges(mxi);
    nodes_left[mxi] = 0;
    mn = min(mn, back_track(nodes_left, depth + 1) + 1);
    add_edges(mxi);
    nodes_left[mxi] = true;
    //szukam sąsiadów mxi O(n)
    vector <int> neighbours;
    for (int i = 1; i <= n; i++)
     if(g[mxi][i])
     neighbours.push_back(i);
    int s = neighbours.size();
    if (s + depth > k) return mn;
    //usuwam krawędzie sąsiadów O(n*s) s <= ans poza tym się amortyzuje mniejszą głębokością, więc nawet lepiej niż zwykłe O(n)
    for (int i: neighbours) {
        remove_edges(i);
        nodes_left[i] = 0;
    }
    mn = min(mn, back_track(nodes_left, depth + s) + s);
    return mn;
}

void solve() {
    int m;
    scanf("%d%d%d", &n, &m, &k);
    for (int i = 1; i <= m; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        degree[a]++; degree[b]++;
        g[a][b] = g[b][a] = true;
    }
    bitset <maxn + 5> b;
    for (int i = 1; i <= n; i++) b[i] = true;
    printf("%d\n", back_track(b));
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //scanf("%d", &t);
    while (t--) solve();
}
