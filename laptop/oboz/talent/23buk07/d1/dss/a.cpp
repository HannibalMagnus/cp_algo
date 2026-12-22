#include <iostream>
#include <vector>
#include <assert.h>
#define maxk 1'000

using namespace std;

struct circle {
    int x, y;
    int range;
    void read() {
        scanf("%d%d%d", &x, &y, &range);
    }
    bool touching(circle a) {
        int dist = (a.x - x) * (a.x - x) + (a.y - y) * (a.y - y);
        return dist <= (range + a.range) * (range + a.range);
    }
    bool touching(int wall, int n = 0, int m = 0) {
        switch (wall) {
            case 0:
                return y <= range;
            case 1:
                return  n - x <= range;
            case 2:
                return m - y <= range;
            case 3:
                return x <= range;
            assert(false);
        }
    }
    void debug() {
        cerr << "x: " << x << " y: " << y << " range: " << range << "\n";
    }
};

circle arr[maxk + 10];
bool vis[maxk + 10];

vector <bool> walls(int v, int k, int n, int m) {
    // cerr << "enter " << v << "\n";
    // arr[v].debug();
    vector <bool> touching(4);
    for (int i = 0; i < 4; i++) touching[i] = arr[v].touching(i, n, m);
    vis[v] = true;
    for (int i = 1; i <= k; i++)
     if (!vis[i])
     if (arr[i].touching(arr[v])) {
        auto temp = walls(i, k, n, m);
        for (int j = 0; j < 4; j++) touching[j] = temp[j] || touching[j];
    }
    // cerr << "exit " << v << "\n";
    return touching;
}

void solve() {
    int n, m, k;
    scanf("%d%d%d", &n, &m, &k);
    for (int i = 1; i <= k; i++) arr[i].read();
    for (int i = 1; i <= k; i++)
     if (!vis[i]) {
        auto temp = walls(i, k, n, m);
        // cerr << i << " " << temp[0] << " " << temp[1] << " " << temp[2] << " " << temp[3] << "\n";
        if (temp[0] && temp[2]) {
            printf("NIE\n");
            return;
        }

    }
    printf("TAK\n");
}

void clear() {
    for (int i = 0; i < sizeof(vis)/sizeof(vis[0]); i++) {
        vis[i] = false;
    }
}

int main() {
    // circle t1, t2;
    // t1.x = 2; t1.y = 1, t1.range = 1;
    // t2.x = 2; t2.y = 3, t2.range = 1;
    // cerr << t2.touching(t1) << "\n";
    int t;
    scanf("%d", &t);
    while (t--) {
        solve();
        clear();
    }
}