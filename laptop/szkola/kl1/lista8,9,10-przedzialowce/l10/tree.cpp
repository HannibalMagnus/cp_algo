#include <iostream>
typedef long long ll;

using namespace std;

const int base = 1 << 20;
class Tree {
    ll T[base << 1];
    ll lz[base << 1];
    int a, b, c;
    void lazy(int u, int size) {
        if (lz[u] != -1) {
            T[u] = lz[u] * size;
            if (u < base) lz[u * 2] = lz[u], lz[u * 2 + 1] = lz[u];
        }
        lz[u] = -1;
    }
    void upd(int u = 1, int low = 0, int high = base - 1) {
        lazy(u, high - low + 1);
        if (high < a || low > b) return;
        if (a <= low && b >= high) {
            // cerr << low << " " << high << "\n";
            lz[u] = c;
            lazy(u, high - low + 1);
            return;
        }
        upd(2 * u, low, (low + high) / 2);
        upd(2 * u + 1, (low + high) / 2 + 1, high);
        T[u] = T[2 * u] + T[2 * u + 1];
    }
    ll que(int u = 1, int low = 0, int high = base - 1) {
        lazy(u, high - low + 1);
        if (high < a || low > b) return 0;
        if (a <= low && b >= high) {
            // cerr << low << " " << high << "\n";
            return T[u];
        }
        ll l = que(2 * u, low, (low + high) / 2);
        ll r = que(2 * u + 1, (low + high) / 2 + 1, high);
        return l + r;
    }
    public:
    void update(int a2, int b2, int c2) {
        a = a2; b = b2; c = c2;
        upd();
    }
    ll query(int a2, int b2) {
        a = a2; b = b2;
        return que();
    }
};

Tree T;

int main() {
    cin.tie(0);
    int q;
    scanf("%d", &q);
    while (q--) {
        // cerr << q;
        string type;
        cin >> type;
        if (type == "update") {
            int a, b, c;
            scanf("%d%d%d", &a, &b, &c);
            // cerr << type << " " << a << " " << b << " " << c << "\n";
            T.update(a, b, c);
        } else {
            int a, b;
            scanf("%d%d", &a, &b);
            // cerr << type << " " << a << " " << b << "\n";
            printf("%lld\n", T.query(a, b));
        }
    }
}