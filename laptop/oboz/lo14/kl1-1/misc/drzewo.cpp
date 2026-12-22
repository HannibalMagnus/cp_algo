#include <iostream>
#define INF 1000000009

using namespace std;

const int base = 1 << 21;

class tree {
    int mx[base << 1];
    int lz[base << 1];
    int a, b, c;
    void lazy(int u) {
        mx[u] += lz[u];
        if (u < base) lz[u * 2] += lz[u], lz[u * 2 + 1] += lz[u];
        lz[u] = 0;
    }
    void upd(int u = 1, int low = 0, int high = base - 1) {
        lazy(u);
        if (high < a || low > b) return;
        if (low <= a && b <= high) {
            lz[u] = c;
            return;
        }
        upd(2 * u, low, (low + high) / 2);
        upd(2 * u + 1, (low + high) / 2 + 1, high);
        mx[u] = max(mx[2 * u], mx[2 * u + 1]);
    }
    int query(int u = 1, int low = 0, int high = base - 1) {
        lazy(u);
        if (high < a || low > b) return -INF;
        if (low <= a && b <= high) {
            return mx[u];
        }
        int l = query(2 * u, low, (low + high) / 2);
        int r = query(2 * u + 1, (low + high) / 2 + 1, high);
        return max(l, r);
    }
    public:
    void update(int a2, int b2, int c2) {
        a = a2; b = b2; c = c2;
        upd();
    }
    int ask(int a2, int b2) {
        a = a2; b = b2;
        return query();
    }
};

tree T;

int main() {
    int n;
    scanf("%d", &n);
    while (n--) {
        int type;
        scanf("%d", &type);
        if (type == 1) {
            int a, b, c;
            scanf("%d%d%d", &a, &b, &c);
            T.update(a, b, c);
        } else {
            int a, b;
            scanf("%d%d", &a, &b);
            printf("%d\n", T.ask(a, b));
        }
    }
}