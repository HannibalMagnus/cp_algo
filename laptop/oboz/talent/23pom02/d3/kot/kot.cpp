#include "kot.h"
#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#define maxn 20'000
typedef long long ll;

template <class T>
auto operator<(ostream &o, T x) -> decltype(x.end(), o) {
    int i = 0;
    for (auto e: x) {
        o << (", ") + 2 * !i++ << e;
    }
    return o << "\n";
}

vector <int> g[maxn + 5];
unordered_map <ll, pair <int, int> > edges;

ll convert(pair <int, int> x) {
    return (ll)x.first * 100000 + x.second;
}

bool visited[maxn + 5];
void bfs(int x = 0) {
    queue <pair <int, int> > q;
    q.push({x, 1});
    visited[x] = true;
    while (!q.empty()) {
        auto v = q.front();
        q.pop();
        // if (v.second != -1) edges[v].second = 1;
        for (auto i: g[v.first])
         if (!visited[i]) {
            visited[i] = true;
            edges[convert({v.first, i})].second = (v.second + 1) % 3;
            q.push({i, (v.second + 1) % 3});
        }
    }
}

vector<int> pokoloruj(int n, int m, int a, int b, vector<int> u, vector<int> v) {
    for (int i = 0; i < m; i++) {
        edges[convert({u[i], v[i]})] = {i, -1};
        edges[convert({v[i], u[i]})] = {i, -1};
        g[u[i]].push_back(v[i]);
        g[v[i]].push_back(u[i]);
    }
    bfs();
    vector <int> result(m, -1);
    for (auto it: edges) {
        result[it.second.first] = max(it.second.second, result[it.second.first]);
        // cerr << it.first << " " << result[it.second.first] << "\n";
    }
    // cerr < result;
    for (auto &i: result) {
        if (i == -1) i = 3;
    }
    // cerr < result;
    return result;
}

int a2, b2;

int idz(vector<int> y) {
    // cerr < y;
    for (int i = 0; i < 3; i++)
     if (y[i] > 0 && y[(i + 2) % 3] == 0)
     return i;
    return -1;
}

void rozpocznij(int a, int b) {
    a2 = a; b2 = b;
}