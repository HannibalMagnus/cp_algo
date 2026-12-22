#include <iostream>
#include <vector>

using namespace std;

const int base = 1 << 20;
int tree[base << 1], tree_mn[base << 1];

void upd(int x, int v) {
    x += base;
    tree[x] = tree_mn[x] = v;
    while (x > 0) {
        x >>= 1;
        tree[x] = tree[x * 2] + tree[x * 2 + 1];
        tree_mn[x] = min(tree_mn[2 * x], tree_mn[2 * x + 1] + tree[2 * x]);
    }
}

bool ask(int a, int b) {
    a += base;
    b += base;
    vector <int> va1, va2, vb1, vb2;
    while (a <= b) {
        if (a % 2 == 1) {
            va1.push_back(tree[a]);
            va2.push_back(tree_mn[a]);
        }
        if (b % 2 == 0) {
            vb1.push_back(tree[b]);
            vb2.push_back(tree_mn[b]);
        }
        a++;
        a >>= 1;
        b--;
        b >>= 1;
    }
    int sm = 0;
    // for (int i = 0; i < va1.size(); i++) {
    //     cerr << va1[i] << " ";
    // }
    // for (int i = vb1.size() - 1; i >= 0; i--) {
    //     cerr << vb1[i] << " ";
    // }
    // cerr << "\n";
    // for (int i = 0; i < va1.size(); i++) {
    //     cerr << va2[i] << " ";
    // }
    // for (int i = vb1.size() - 1; i >= 0; i--) {
    //     cerr << vb2[i] << " ";
    // }
    // cerr << "\n";
    for (int i = 0; i < va1.size(); i++) {
        if (sm + va2[i] < 0) return false;
        sm += va1[i];
    }
    for (int i = vb1.size() - 1; i >= 0; i--) {
        if (sm + vb2[i] < 0) return false;
        sm += vb1[i];
    }
    if (sm != 0) return false;
    return true;
}

int main() {
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 0; i < n; i++) {
        char c;
        cin >> c;
        // cerr << c;
        if (c == '(') upd(i, 1);
        else upd(i, -1);
    }
    // cerr << "\n";
    while (q--) {
        int a, b;
        scanf("%d%d", &a, &b);
        // cerr << a << " " << b << "\n";
        if (ask(a - 1, b - 1)) printf("TAK\n");
        else printf("NIE\n");
    }
}