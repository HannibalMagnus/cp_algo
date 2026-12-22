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
#define maxn 200
typedef long long ll;
typedef long double ld;

const int p = 13;

int conv(int v, int bitmask) {
   return (v << p) + bitmask;
}
pair <int, int> conv(int x) {
    return {x >> p, x % (1 << p)};
}

vector <tuple <int, int, int> > g[maxn + 5];
int smiths[maxn + 5];

const int max_gsize = (maxn + 5) * (1 << p);
int dist[max_gsize];
bool visited[max_gsize];
void bfs(int start) {
    priority_queue <decrease(pii)> q;
    q.push({0, conv(start, 0)});
    while (!q.empty()) {
        auto [cost, x] = q.top();
        auto [v, swords] = conv(x);
        debug(cost, v, swords);
        q.pop();
        if (!visited[x]) {
            visited[x] = true;
            dist[x] = cost;
            swords |= smiths[v];
            for (auto [i, time, monsters]: g[v])
            if ((monsters & (~swords)) == 0) {
                int v2 = conv(i, swords);
                if (!visited[v2]) {
                    q.push({dist[x] + time, v2});
                }
            }
        }
    }
}

int main() {
    int n, m, p2, k;
    scanf("%d%d%d%d", &n, &m, &p2, &k);
    if (n == 1) {
        printf("0\n");
        exit(0);
    }
    while (k--) {
        int vil, swords;
        scanf("%d%d", &vil, &swords);
        while (swords--) {
            int sword;
            scanf("%d", &sword);
            smiths[vil] |= 1 << (sword - 1);
        }
    }
    while (m--) {
        int a, b, c, d;
        scanf("%d%d%d%d", &a, &b, &c, &d);
        int tmp_bitmask = 0;
        while (d--) {
            int tmp;
            scanf("%d", &tmp);
            tmp_bitmask |= 1 << (tmp - 1);
        }
        debug(a, b, tmp_bitmask);
        g[a].push_back({b, c, tmp_bitmask});
        g[b].push_back({a, c, tmp_bitmask});
    }
    for (int i = 1; i <= n; i++) debug(i, g[i]);
    bfs(1);
    int mn = inf;
    for (int i = 0; i < (1 << p2); i++)
     if (dist[conv(n, i)] != 0) 
     mn = min(mn, dist[conv(n, i)]);
    printf("%d\n", (mn == inf)? -1 :  mn);
    return 0;
}