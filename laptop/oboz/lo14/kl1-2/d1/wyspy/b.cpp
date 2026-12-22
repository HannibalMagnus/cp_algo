#include <iostream>
#include <unordered_map>
#define maxm 10
const int base = 1 << maxm;

using namespace std;

int arr[base + 10][base + 10];
void fill(int x1, int y1, int x2, int y2) {
    for (int i = x1; i <= x2; i++) for (int j = y1; j <= y2; j++) arr[i][j] = 1;
}

void read(int x1, int y1, int x2, int y2) {
    char c;
    cin >> c;
    if (c == '1') {
        fill(x1, y1, x2, y2);
        return;
    } else if (c == '4') {
        int ax = (x1 + x2) / 2, ay = (y1 + y2) / 2;
        read(x1, y1, ax, ay);
        read(ax + 1, y1, x2, ay);
        read(x1, ay + 1, ax, y2);
        read(ax + 1, ay + 1, x2, y2);
    }
}

int to_int(int x, int y) {return x * (base + 5) + y;}
pair<int, int> to_cords(int x) {return {x / (base + 5), x % (base + 5)};}
int father[(base + 10) * (base + 10)];
void set_fathers(int n) {
    for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) father[to_int(i, j)] = to_int(i, j);
}

int find(int x) {
    return (father[x] == x) ? x : father[x] = find(father[x]);
}

void uni(int a, int b) {
    // cerr << "'" << to_cords(a).first << " " << to_cords(a).second << "'" << to_cords(b).first << " " << to_cords(b).second << "'" << a << " " << b;
    a = find(a);
    b = find(b);
    father[b] = a;
}

unordered_map <int, int> mp;

void load_map(int n) {
    for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) if (arr[i][j] == 1) mp[find(to_int(i, j))]++;
}

int main() {
    cin.tie(0);
    int m;
    scanf("%d", &m);
    int n = 1 << m;
    read(1, 1, n, n);
    // for (int i = 1; i <= n; i++) {
    //     for (int j = 1; j <= n; j++) cerr << arr[i][j];
    //     cerr << "\n";
    // }
    set_fathers(n);
    for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) if (arr[i][j] == 1) {
        if (i > 1 && arr[i - 1][j] == 1) uni(to_int(i, j), to_int(i - 1, j));
        if (i < n && arr[i + 1][j] == 1) uni(to_int(i, j), to_int(i + 1, j));
        if (j > 1 && arr[i][j - 1] == 1) uni(to_int(i, j), to_int(i, j - 1));
        if (j < n && arr[i][j + 1] == 1) uni(to_int(i, j), to_int(i, j + 1));
    }
    // for (int i = 1; i <= n; i++) {
    //     for (int j = 1; j <= n; j++) cerr << father[to_int(i, j)] << " ";
    //     cerr << "\n";
    // }
    load_map(n);
    int mx = 0;
    for (auto i: mp) {
        mx = max(mx, i.second);
    }
    printf("%lu\n%d\n", mp.size(), mx);
}