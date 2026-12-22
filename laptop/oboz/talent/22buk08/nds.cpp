#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int base = 1 << 20;
int tree[base << 1];

void upd(int v, int x) {
    v+=base;
    tree[v] = x;
    while (v > 0) {
        v >>= 1;
        tree[v] = max(tree[2 * v], tree[2 * v + 1]);
    }
}

int ask(int a, int b) {
    a += base;
    b += base;
    int mx = 0;
    while (a <= b) {
        if (a % 2 == 1) mx = max(mx, tree[a]);
        if (b % 2 == 0) mx = max(mx, tree[b]);
        a = (a + 1) >> 1;
        b = (b - 1) >> 1;
    }
    return mx;
}

pair<int, int> tab[100005];

bool comp(pair<int, int> a, pair<int, int> b) {
    if (a.first < b.first) return true;
    else if (a.second > b.second) return true;
    return false;
}

int main() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> tab[i].first >> tab[i].second;
        tab[i].second *= -1;
    }
    sort(tab, tab + n);
    // for (int i = 0; i < n; i++) {
    //     cout << tab[i].first << " " << -tab[i].second << "\n";
    // }
    for (int i = 0; i < n; i++) {
        upd(-tab[i].second, ask(-tab[i].second, 1000006) + 1);
        // for (int j = 0; j < 62; j++) {
        //     cout << tree[j + base] << " ";
        // }
        // cout << "\n";
    }
    cout << ask(0, 1000006);
}