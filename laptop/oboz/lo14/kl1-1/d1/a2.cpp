#include <iostream>
#include <algorithm>
#define min_inf -2000000000
#define inf 2000000000

using namespace std;

const int base = 1 << 20;
int tree_max[base << 1];
pair <int, int> tab[1000006];

void clear() {
    for (int i = 0; i < 2 * base; i++) tree_max[i] = min_inf;
}

void upd(int x, int v1) {
    x += base;
    tree_max[x] = v1;
    while (x > 0) {
        x >>= 1;
        tree_max[x] = max(tree_max[x], v1);
    }
}

int ask_max(int a, int b) {
    a += base;
    b += base;
    int scr = min_inf;
    while (a <= b) {
        scr = max({scr, tree_max[a], tree_max[b]});
        if (a == 0) break;
        a++;
        b--;
        a >>= 1;
        b >>= 1;
    }
    return scr;
}

int main() {
    int n;
    scanf("%d", &n);
    clear();
    for (int i = 0; i < n; i++) {
        scanf("%d%d", &tab[i].first, &tab[i].second);
        upd(i, tab[i].first);
    }
    // for (int i = 0; i < n; i++) for (int j = i; j < n; j++) cerr << i << " " << j << ": " << ask_max(i, j) << "\n";
    int mn = tab[0].first;
    int ind = 0;
    while (tab[ind].second >= mn && ind < n) {
        mn = max(mn, tab[ind].first);
        ind++;
    }
    if (ind == n) {
        printf("%d\n", n);
        return 0;
    }
    int mx = min_inf;
    int tail = 0;
    for (int head = 0; head < n; head++) {
        while (ask_max(tail, head) > tab[head].second) tail++;
        mx = max(mx, head - tail + 1);
    }
    printf("%d\n", mx);
}