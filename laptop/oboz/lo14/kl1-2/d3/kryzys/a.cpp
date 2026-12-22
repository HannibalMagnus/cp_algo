#include <iostream>
#include <assert.h>

using namespace std;

struct gauss_xor {
    int T[33];
    gauss_xor(int start = -1) {
        for (int i = 0; i < 33; i++) T[i] = 0;
        if (start != -1)  {
            T[__builtin_clz(start)] = start;
            // for (int i = 0; i < 33; i++) cerr << T[i] << " ";
            // cerr << "gauss start " << start << "\n";
        }
    }
    gauss_xor operator+=(int &x) {
        while (x > 0 && T[__builtin_clz(x)] > 0) {
            x ^= T[__builtin_clz(x)];
        }
        T[__builtin_clz(x)] ^= x;
        return *this;
    }
    // gauss_xor merge(gauss_xor x) {
    gauss_xor operator+(gauss_xor &x) {
        gauss_xor temp;
        for (int i = 0; i < 33; i++) temp.T[i] = T[i];
        for (int i = 0; i < 33; i++) {
            temp += x.T[i];
        }
        return temp;
    }
    // gauss_xor operator=(gauss_xor &x) {
    //     for (int i = 0; i < 33; i++) T[i] = x.T[i];
    //     return *this;
    // }
    bool exists(int x) {
        while (x > 0 && T[__builtin_clz(x)] > 0) {
            x ^= T[__builtin_clz(x)];
        }
        if (x == 0) return true;
        return false;
    }
    int mx() {
       int x = 0;
       for (int i = 32; i >= 0; i++) {
            if (x ^ T[i] > x) x ^= T[i];
       }
       return x;
    }
};

const int base = 1 << 20;
class Tree {
    public:
    gauss_xor T[base << 1];
    int lz[base << 1];
    int a, b, c;
    void lazy(int u) {
        T[u] = gauss_xor(lz[u]);
        if (u < base) lz[u * 2] = lz[u], lz[u * 2 + 1] = lz[u];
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
        T[u] = T[2 * u] + T[2 * u + 1];
    }
    gauss_xor que(int u = 1, int low = 0, int high = base - 1) {
        lazy(u);
        if (high < a || low > b) return gauss_xor();
        if (low <= a && b <= high) {
            return T[u];
        }
        gauss_xor l = que(2 * u, low, (low + high) / 2);
        gauss_xor r = que(2 * u + 1, (low + high) / 2 + 1, high);
        return l + r;
    }
    public:
    void update(int a2, int b2, int c2) {
        a = a2; b = b2; c = c2;
        upd();
    }
    gauss_xor query(int a2, int b2) {
        a = a2; b = b2;
        return que();
    }
};

Tree t;

int main() {
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; i++) {
        int x;
        scanf("%d", &x);
        t.update(i, i, x);
        // cerr << t.lz[1048577] << "-----------------------\n";
    }
    cerr << "\n";
    for (int i = base + 1; i <= base + n; i++) {
        cerr << i - base << " " << t.lz[i] << "\n";
        t.lazy(i);
        for (int j = 31; j > 25; j--) cerr << t.T[i].T[j] << " ";
        cerr << "\n";
    }
    while (q--) {
        string type;
        cin >> type;
        cerr << type << " ";
        if (type == "aktualizacja") {
            int x, y, z;
            scanf("%d%d%d", &x, &y, &z);
            cerr << x << " " << y << " " << z << "\n";
            t.update(x, y, z);
            cerr << '`';
        } else if (type == "maksymalizacja") {
            int x, y;
            scanf("%d%d", &x, &y);
            cerr << x << " " << y <<  "\n";
            cerr << t.query(x, y).T[3];
            printf("%d\n", t.query(x, y).mx());
            cerr << '`';
        } else if (type == "lustracja") {
            int x, y, z;
            scanf("%d%d%d", &x, &y, &z);
            cerr << x << " " << y << " " << z << "\n";
            if (t.query(x, y).exists(z)) printf("TAK\n");
            else printf("NIE\n");
            cerr << '`';
        } else {
            // cerr << "Invalid type " << type << "\n";
            assert(false);
        }
    }
}