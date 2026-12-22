#include <iostream>
#include <vector>
#include <assert.h>

using namespace std;

vector <pair<int, int> > edges;

void merge(int l, int r) {
    if(l >= r) return;
    if (r - l + 1 <= 5) {
        merge(l, (l + r) / 2);
        merge((l + r) / 2 + 2, r);
        for (int i = l; i <= r; i++) if (i != (l + r) / 2 + 1) edges.push_back({i, (l + r) / 2 + 1});
    } else if (r - l + 1 <= 10) {
        merge(l, l + (r - l) / 3);
        merge(l + (r - l) / 3 + 2, l + 2 * (r - l) / 3);
        merge(l + 2 * (r - l) / 3 + 2, r);
        for (int i = l; i <= l + 2 * (r - l) / 3; i++) if (i != l + (r - l) / 3 + 1) edges.push_back({i, l + (r - l) / 3 + 1});
        for (int i = l + (r - l) / 3 + 2; i <= r; i++) if (i != l + 2 * (r - l) / 3 + 1) edges.push_back({i, l + 2 * (r - l) / 3 + 1});
        edges.push_back({l + (r - l) / 3 + 1, l + 2 * (r - l) / 3 + 1});
    } else if (r - l + 1 <= 80) {
        int m1 = l + (r - l) / 4, m2 = l + (r - l) / 2, m3 = l + 3 * (r - l) / 4;
        merge(l, m1);
        merge(m1 + 2, m2);
        merge(m2 + 2, m3);
        merge(m3 + 2, r);
        for (int i = l; i <= m2; i++) if (i != m1 + 1) edges.push_back({i, m1 + 1});
        for (int i = m1; i <= m3; i++) if (i != m2 + 1) edges.push_back({i, m2 + 1});
        for (int i = m2; i <= r; i++) if (i != m3 + 1) edges.push_back({i, m3 + 1});
        edges.push_back({m1 + 1, m2 + 1});
        edges.push_back({m1 + 1, m3 + 1});
        edges.push_back({m2 + 1, m3 + 1});
    } else {
        int m1 = l + (r - l) / 5, m2 = l + 2 * (r - l) / 5, m3 = l + 3 * (r - l) / 5, m4 = l + 4 * (r - l) / 5;
        merge(l, m1);
        merge(m1 + 2, m2);
        merge(m2 + 2, m3);
        merge(m3 + 2, m4);
        merge(m4 + 2, r);
        for (int i = l; i <= m2; i++) if (i != m1 + 1) edges.push_back({i, m1 + 1});
        for (int i = m1; i <= m3; i++) if (i != m2 + 1) edges.push_back({i, m2 + 1});
        for (int i = m2; i <= m4; i++) if (i != m3 + 1) edges.push_back({i, m3 + 1});
        for (int i = m3; i <= r; i++) if (i != m4 + 1) edges.push_back({i, m4 + 1});
        edges.push_back({m1 + 1, m2 + 1});
        edges.push_back({m1 + 1, m3 + 1});
        edges.push_back({m1 + 1, m4 + 1});
        edges.push_back({m2 + 1, m3 + 1});
        edges.push_back({m2 + 1, m4 + 1});
        edges.push_back({m3 + 1, m4 + 1});
    }
}

int main() {
    int n, r;
    scanf("%d%d", &n, &r);
    merge(1, n);
    cerr << edges.size() << "\n";
    assert(edges.size() <= n * 5 * r);
    printf("%d\n", edges.size());
    for (auto i: edges) printf("%d %d\n", i.first, i.second);
}