#include "kot.h"
#include <assert.h>
#include <algorithm>
#include <iostream>
#include <queue>
#include <unordered_map>
#define maxn 20000
typedef long long ll;

template <class T>
auto operator<(ostream &o, T x) -> decltype(x.end(), o) {
    int i = 0;
    for (auto e: x) {
        o << (", ") + 2 * !i++ << e;
    }
    o << "\n";
    return o;
}

vector <int> g[maxn + 5];
unordered_map <ll, pair <int, int> > edges;

ll convert(pair <int, int> x) {
    if (x.first > x.second) swap(x.first, x.second);
    return (ll)x.first * 100000 + x.second;
}

bool visited[maxn + 5];
int dist[maxn + 5];
void bfs(int x = 0) {
    queue <int> q;
    q.push(x);
    visited[x] = true;
    dist[x] = 0;
    while (!q.empty()) {
        auto v = q.front();
        q.pop();
        for (auto i: g[v])
         if (!visited[i]) {
            visited[i] = true;
            dist[i] = dist[v] + 1;
            q.push(i);
        }
    }
}

int path[] = {0, 1, 1, 0, 0, 1};
void dfs(int v = 0, int father = -1, int prev = 0, int path_seq = 0) {
    if (g[v].size() == 2) {
        int i = (g[v][0] != father)? g[v][0]: g[v][1];
        if (father >= 0) edges[convert({v, father})].first = path[path_seq] ^ prev;
        dfs(i, v, prev, (path_seq + 1) % 6);
    } else {
        if (father >= 0) edges[convert({v, father})].first = prev;
        for (int i: g[v])
         if (i != father)
         dfs(i, v, (path_seq == 0)? !prev: path[path_seq] ^ prev);
    }
}

vector<int> pokoloruj(int n, int m, int a, int b, vector<int> u, vector<int> v) {
    for (int i = 0; i < m; i++) {
        g[u[i]].push_back(v[i]);
        g[v[i]].push_back(u[i]);
    }
    if (a >= 3) {
        n++; b++;
        bfs();
        vector <int> result(m);
        for (int i = 0; i < m; i++) {
            if (dist[u[i]] > dist[v[i]]) swap(u[i], v[i]);
            result[i] = (dist[u[i]] == dist[v[i]]) ? ((dist[u[i]]) % 3) : (min(dist[v[i]], dist[u[i]]) % 3);
        }
        // cerr < result;
        return result;
    } else {
        for (int i = 0; i < m; i++) edges[convert({v[i], u[i]})] = {0, i};
        dfs();
        vector <int> result(m, 0);
        for (auto it: edges) {
            assert(it.second.second >= 0 && it.second.second < m);
            result[it.second.second] = it.second.first;
        }
        cerr < result;
        return result;
    }
}

int a2, b2;
void rozpocznij(int a, int b) {
    a2 = a; b2 = b;
}

bool onstart = true;
bool path_done = false;
vector <int> went_through;
int came_back = 0;

vector <int> rev[] = {{0, 1, 1, 0, 1}, {1, 1, 0, 1, 0}, {1, 0, 1, 0, 0}, {0, 1, 0, 0, 1}, {1, 0, 0, 1, 1}, {0, 0, 1, 1, 0}};

int idz(vector<int> y) {
    if (a2 >= 3) {
        for (int i = 0; i < 3; i++)
        if (y[i] > 0 && y[(i + 2) % 3] == 0)
        return i;
        return -1;
    }
    onstart = false;
    if (y[0] + y[1] - (int)onstart <= 1 && !path_done) {
        if (y[0] + y[1] == 0) {
            path_done = true;
            return -1;
        }
        if (went_through.size() >= 4) {
            path_done = true;
            went_through.push_back((y[0] > 0)? 0 : 1);
            for (auto re: rev)
             if (re == went_through)
             return -1;
            return (y[0] > 0)? 0 : 1;
        }
        if ((y[0] + y[1] == 2 && onstart) || (y[0] + y[1] == 1)) {
            if (y[0] > 0) {
                if (onstart) went_through.push_back((y[0] == 2)? 0 : 1);
                went_through.push_back(0);
                return 0;
            } else {
                if (onstart) went_through.push_back(1);
                went_through.push_back(1);
                return 1;
            }
        }
    }
    path_done = true;
    if (y[0] > 1 && y[1] > 0) return 1;
    if (y[1] > 1 && y[0] > 1) return 0;
    if (y[0] == 1) return 0;
    if (y[1] == 1) return 1;
    return -1;
}