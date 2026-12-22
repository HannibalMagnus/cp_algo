
#include <iostream>
#include <queue>
#define inf 2000000000
typedef std::priority_queue <std::pair <int, int>, std::vector <std::pair <int, int>>, std::greater<std::pair <int, int> > > pq_int_int_greater;

using namespace std;

template <class T>
auto operator<(ostream &o, T x) -> decltype(x.end(), o) {
    int i = 0;
    for (auto e: x) o << (", ") + 2 * !i++ << e;
    return o << "\n";
}

struct tree {
    int x, y, index;
    tree (int set_x = 0, int set_y = 0, int set_index = 0) {
        x = set_x;
        y = set_y;
        index = set_index;
    }
};

struct jump {
    int x0, y0, x1, y1, cost;
    jump (int set_x0 = 0, int set_y0 = 0, int set_x1 = 0, int set_y1 = 0, int set_cost = 0) {
        cost = set_cost;
        x0 = set_x0;
        y0 = set_y0;
        x1 = set_x1;
        y1 = set_y1;
    }
};
auto operator<<(ostream &o, jump x) {
    o << "x0 " << x.x0 << " x1 " << x.x1 << " y0 " << x.y0 << " y1 " << x.y1 << " cost " << x.cost << "\n";
}

struct routes {
    vector <jump> jumps;
    vector <pair <int, int>> dest;
    int costs[200];
    routes() {
        for (int &i: costs) i = inf;
    }
};

tree trees[200];
routes g[200];

void process_jumps(routes &r) {
    for (jump j: r.jumps)
     for (tree t: trees)
     if (j.x0 <= t.x && j.y0 <= t.y && t.x <= j.x1 && t.y <= j.y1)
     if (r.costs[t.index] > j.cost)
     r.costs[t.index] = j.cost;
    for (int i = 0; i < 200; i++)
     if (r.costs[i] < inf) 
     r.dest.push_back({r.costs[i], i});
}

int dist[200];
bool visited[200];
void dijkstra() {
    pq_int_int_greater pq;
    pq.push({0, 1});
    while (!pq.empty()) {
        auto v = pq.top();
        pq.pop();
        if (!visited[v.second]) {
            visited[v.second] = true;
            dist[v.second] = v.first;
            for (auto i: g[v.second].dest)
             if (!visited[i.second])
             pq.push({i.first + v.first, i.second});
        }
    }
}

int main() {
    int n, m, w, h;
    scanf("%d%d%d%d", &n, &m, &w, &h);
    for (int i = 1; i <= n; i++) {
        int x, y;
        scanf("%d%d", &x, &y);
        trees[i] = tree(x, y, i);
    }
    for (int i = 1; i <= m; i++) {
        int d, x0, y0, x1, y1, t;
        scanf("%d%d%d%d%d%d", &d, &t, &x0, &x1, &y0, &y1);
        g[d].jumps.push_back(jump(x0, y0, x1, y1, t));
    }
    for (int i = 1; i <= n; i++) process_jumps(g[i]);
    // int k = 0;
    // for (int i = 1; i <= n; i++) {
    //     for (auto j: g[i].dest) cerr << (", ") + 2 * !k++ << j.first << " " << j.second;
    //     cerr << "\n";
    // }
    // for (int i = 1; i <= n; i++) (cerr < g[i].jumps) << "\n";
    dijkstra();
    for (int i = 2; i <= n; i++) printf("%d\n", dist[i]);
}