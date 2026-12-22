#include <iostream>
#include <assert.h>

using namespace std;

int arr[25];

int xor_(int bitmask) {
    int scr = 0;
    for (int i = 0; i < 25; i++) if ((1 << i) & bitmask) scr ^= arr[i];
    return scr;
}

int maksymalizacja(int x, int y) {
    int mx = 0;
    for (int i = 0; i < (1 << (y - x + 1)); i++) {
        mx = max(mx, xor_(i << x));
        // cerr << '"' << mx;
    }
    // cerr << "\n";
    return mx;
}

bool lustracja(int x, int y, int z) {
    for (int i = 0; i < (1 << (y - x + 1)); i++) {
        if (xor_(i << x) == z) return true;
    }
    return false;
}

void aktualizacja(int x, int y, int z) {
    for (int i = x; i <= y; i++) {
        arr[i] = z;
    }
}

int main() {
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; i++) scanf("%d", &arr[i]);
    while (q--) {
        string type;
        cin >> type;
        if (type == "aktualizacja") {
            int x, y, z;
            scanf("%d%d%d", &x, &y, &z);
            aktualizacja(x, y, z);
        } else if (type == "maksymalizacja") {
            int x, y;
            scanf("%d%d", &x, &y);
            printf("%d\n", maksymalizacja(x, y));
        } else if (type == "lustracja") {
            int x, y, z;
            scanf("%d%d%d", &x, &y, &z);
            if (lustracja(x, y, z)) printf("TAK\n");
            else printf("NIE\n");
        } else {
            // cerr << "Invalid type " << type << "\n";
            assert(false);
        }
    } 
}