#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
typedef long long ll;

using namespace std;

char tab[2137][2137];

//sumy prefiksowe
int smp[2137][2137];
int get_smp(int i, int j) {return (i <= 0 || j <= 0) ? 0 : smp[i][j];}
void print_smp(int n) {for (int i = 1; i <= n; i++) {for (int j = 1; j <= n; j++) cerr << smp[i][j] << " "; cerr << "\n";}}
int get_sum(int i1, int j1, int i2, int j2) {
    if (i1 > i2) swap(i1, i2);
    if (j1 > j2) swap(j1, j2);
    return get_smp(i1, j1) - get_smp(i2 - 1, j1) - get_smp(j1, j2 - 1) + get_smp(i2 - 1, j2 - 1);
}
void set_smp(int i, int j, char target) {
    smp[i][j] = get_smp(i - 1, j) + get_smp(i, j - 1) - get_smp(i - 1, j - 1) + (int)(tab[i][j] == target);
}

int max_box[2137][2137];
void print_max_box(int n) {for (int i = 1; i <= n; i++) {for (int j = 1; j <= n; j++) cerr << max_box[i][j] << " "; cerr << "\n";}}
bool check(int i, int j, int x, int n) {
    if (i - x <= 0 || j - x <= 0 || i + x > n || j + x > n) return false;
    if (get_sum(i - x, j - x, i + x, j + x) > 0) return false;
    return true;
}
int bs(int i, int j, int n) {
    int l = 1, r = n;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (check(i, j, mid, n)) l = mid;
        else r = mid - 1;
    }
    if (check(i, j, l, n)) return l;
    else return r;
}
void set_max_box(int i, int j, int n) {
    cerr << "'" << i << " " << j << "'";
    if (tab[i][j] == '.') max_box[i][j] = bs(i, j, n);
}

bool vis[2137][2137];
void clear_vis(int n) {for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) vis[i][j] = false;}

int max_box_route[2137][2137];
void clear_route(int n) {for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) max_box_route[i][j] = 0;}
void print_route(int n) {for (int i = 1; i <= n; i++) {for (int j = 1; j <= n; j++) cerr << max_box_route[i][j] << " "; cerr << "\n";}}

priority_queue <pair <int, pair <int, int>>> pq;
void dijkstra (int start_i, int start_j, int n) {
    pq.push({max_box[start_i][start_j], {start_i, start_j}});
    vis[start_i][start_j] = true;
    max_box_route[start_i][start_j] = max_box_route[start_i][start_j];
    while (!pq.empty()) {
        auto temp = pq.top();
        int i = temp.second.first, j = temp.second.second;
        vis[i][j] = true;
        int mx = temp.first;
        pq.pop();
        if (!vis[i][j]) {
            max_box_route[i][j] = mx;
            pair <int, int> neighbours[] = {{i, j - 1}, {i, j + 1}, {i - 1, j}, {i + 1, j}};
            for (auto k: neighbours) {
                if (0 < k.first && k.first <= n && 0 < k.second && k.second <= n)
                if (tab[k.first][k.second] == '.')
                if (!vis[k.first][k.second])
                pq.push({min(mx, max_box[k.first][k.second]), k});
            }
        }
    }
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) cin >> tab[i][j];
    for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) set_smp(i, j, '#');
    for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) set_max_box(i, j, n);
    cerr << "smp\n";
    print_smp(n);
    // cerr << get_smp(3, 3) << " " << smp[3][3] << " " << get_sum(1, 1, 3, 3) << "\n";
    cerr << "\nmax_box\n";
    print_max_box(n);
    cerr << "\n\n";
    int m;
    scanf("%d", &m);
    while (m--) {
        int i1, j1, i2, j2;
        scanf("%d%d%d%d", &i1, &j1, &i2, &j2);
        clear_vis(n), clear_route(n);
        dijkstra(i1, j1, n);
        // print_route(n);
        printf("%d\n", max_box_route[i2][j2]);
        // printf("%d\n", pathfind(i1, j1, {i2, j2}, n));
    }
}