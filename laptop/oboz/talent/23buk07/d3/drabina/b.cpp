#include <bits/stdc++.h>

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
#define inf 2'000'000'000
#define pii pair<int,int>
typedef long long ll;

vector <pii> g[20000];
int dist[20000];
bool vis[20000];
priority_queue <pii, vector <pii>, greater<pii>> pq;
void clear(int n) {
    for (int i = 0; i <= n; i++) {
        vis[i] = false;
        dist[i] = inf;
    }
}

void dijkstra(int x) {
    pq.push({0, x});
    while (!pq.empty()) {
        int v = pq.top().second;
        if (!vis[v]) {
            dist[v] = pq.top().first;
            vis[v] = true;
            for (auto i: g[v])
             if (!vis[i.first])
             pq.push({dist[v] + i.second, i.first});
        }
        pq.pop();
    }
}

void update(int a, int b, int c) {
    for (auto &i: g[a])
     if (i.first == b) {
        i.second = c;
        break;
    }
}

signed main() {
    int n, t;
    scanf("%d%d", &n, &t);
    for (int i = 1; i < n; i++) {
        int x;
        scanf("%d", &x);
        g[2 * i - 1].push_back({2 * i + 1, x});
    }
    for (int i = 1; i < n; i++) {
        int x;
        scanf("%d", &x);
        g[2 * i].push_back({2 * i + 2, x});
    }
    for (int i = 1; i <= n; i++) {
        int x;
        scanf("%d", &x);
        g[2 * i - 1].push_back({2 * i, x});
        g[2 * i].push_back({2 * i - 1, x});
    }
    while (t--) {
        char type;
        cin >> type;
        if (type == 'Z') {
            int a, b, c;
            scanf("%d%d%d", &a, &b, &c);
            update(a, b, c);
            update(b, a, c);
        } else {
            int a, b;
            scanf("%d%d", &a, &b);
            dijkstra(a);
            printf("%d\n", dist[b]);
            clear(2 * n + 1);
        }
    }
}
