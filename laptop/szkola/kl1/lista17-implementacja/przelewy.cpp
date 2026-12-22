#include <iostream>
#include <queue>
#define inf 1'000'000'009

using namespace std;

struct position {
    int a;
    int b;
    int c;
    position(int set_a = 0, int set_b = 0, int set_c = 0) {
        a = set_a;
        b = set_b;
        c = set_c;
    }
};

int operator++(position &pos) {
    return pos.a + pos.b * 201 + pos.c * 40401;
}

int a, b, c, d;
int dist[220][220][220];
void clear_dist() {
    for (int i = 0; i < 220; i++)
     for (int j = 0; j < 220; j++)
     for (int k = 0; k < 220; k++)
     dist[i][j][k] = inf;
    dist[0][0][0] = 0;
}

bool visited(position pos) {
    return dist[pos.a][pos.b][pos.c] != inf;
}

void pour(int &x, int &y, int max_y) {
    if (x + y > max_y) {
        x -= max_y - y;
        y = max_y;
    } else {
        y = x + y;
        x = 0;
    }
}

vector <position> combinations(position p) {
    vector <position> result;
    position temp = p;
    temp.a = 0;
    if (!visited(temp)) result.push_back(temp);
    temp = p;
    temp.b = 0;
    if (!visited(temp)) result.push_back(temp);
    temp = p;
    temp.c = 0;
    if (!visited(temp)) result.push_back(temp);
    temp = p;
    temp.a = a;
    if (!visited(temp)) result.push_back(temp);
    temp = p;
    temp.b = b;
    if (!visited(temp)) result.push_back(temp);
    temp = p;
    temp.c = c;
    if (!visited(temp)) result.push_back(temp);
    for (int i = 0; i < 3; i++)
     for (int j = 0; j < 3; j++)
     if (i != j) {
        temp = p;
        pour (
            (i == 0) ? temp.a : ((i == 1) ? temp.b : temp.c),
            (j == 0) ? temp.a : ((j == 1) ? temp.b : temp.c),
            (j == 0) ? a : ((j == 1) ? b : c)
        );
        if (!visited(temp)) result.push_back(temp);
    }
    return result;
}

queue <position> q;
int bfs() {
    q.push(position());
    while (!q.empty()) {
        position v = q.front();
        q.pop();
        if (v.a == d || v.b == d || v.c == d) return dist[v.a][v.b][v.c];
        auto comb = combinations(v);
        for (auto x: comb) {
            dist[x.a][x.b][x.c] = dist[v.a][v.b][v.c] + 1;
            q.push(x);
        }
    }
    return inf;
}

int main() {
    // a = 6, b = 5, c = 7;
    // position x(3, 4, 2);
    // auto comb = combinations(x);
    // for (auto i: comb) printf("%d %d %d\n", i.a, i.b, i.c);
    scanf("%d%d%d%d", &a, &b, &c, &d);
    clear_dist();
    int x = bfs();
    if (x == inf) printf("NIE\n");
    else printf("%d\n", x);
    return 0;
}