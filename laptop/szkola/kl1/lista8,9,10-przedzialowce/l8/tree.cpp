#include <iostream>
#define INF 1000000009
typedef long long ll;

using namespace std;

const int base = 1 << 21;

class tree {
    ll t[base << 1];
    ll lz[base << 1];
    ll size[base << 1];
    int set_size(int v = 1) {
        if (v >= base) return size[v] = 1;
        return size[v] = set_size(2 * v) + set_size(2 * v + 1);
    }
    int a, b, c;
    void lazy(int u) {
        t[u] += lz[u] * size[u];
        if (u < base) lz[u * 2] += lz[u], lz[u * 2 + 1] += lz[u];
        lz[u] = 0;
    }
    void upd(int u = 1, int low = 0, int high = base - 1) {
        lazy(u);
        if (high < a || low > b) return;
        if (low >= a && b >= high) {
            // cerr << low << " " << high << "\n";
            lz[u] = c;
            return;
        }
        upd(2 * u, low, (low + high) / 2);
        upd(2 * u + 1, (low + high) / 2 + 1, high);
        t[u] = t[2 * u] + t[2 * u + 1];
    }
    ll que(int u = 1, int low = 0, int high = base - 1) {
        lazy(u);
        if (high < a || low > b) return 0;
        if (low >= a && b >= high) return t[u];
        ll l = que(2 * u, low, (low + high) / 2);
        ll r = que(2 * u + 1, (low + high) / 2 + 1, high);
        return l + r;
    }
    public:
    tree() {
        set_size();
        for (int i = 0; i < (base << 1); i++) t[i] = lz[i] = 0;
    }
    void update(int a2, int b2, int c2) {
        a = a2; b = b2; c = c2;
        upd();
    }
    ll query(int a2, int b2) {
        a = a2; b = b2;
        return que();
    }
};

tree T;

int main() {
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; i++) {
        int temp; scanf("%d", &temp);
        T.update(i, i, temp);
    }
    while (q--) {
        string type;
        cin >> type;
        if (type == "update") {
            int a, b, c;
            scanf("%d%d%d", &a, &b, &c);
            // cerr << type << " " << a << " " << b << " " << c << "\n";
            T.update(a, b, c);
        } else {
            int a;
            scanf("%d", &a);
            // cerr << type << " " << a << "\n";
            printf("%lld\n", T.query(a, a));
        }
    }
}