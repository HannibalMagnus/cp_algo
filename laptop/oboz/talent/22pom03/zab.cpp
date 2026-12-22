#include <iostream>

using namespace std;

const int base = 1 << 18;
int tree[base << 1];

void upd(int v, int x) {
    v += base;
    tree[v] = x;
    v >>= 1;
    while (v > 0) {
        tree[v] = min(tree[v * 2], tree[v * 2 + 1]);
        v >>= 1;
    }
}

int q(int a, int b) {
    int val = 1e9;
    a += base;
    b += base;
    while (a <= b) {
        val = min(val, min(tree[a], tree[b]));
        a = (a + 1) / 2;
        b = (b - 1) / 2;
    }
    return val;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    int n, m;
    char b;
    cin >> n >> m >> b;
    string s;
    cin >> s;

    while (m--) {
        for (int i = 1; i <= n; i++) upd(i, 1e9);
        int x;
        cin >> x;
        if (b == 'L') {
            upd (0, 0);
            for (int i = 1; i <= n + 1; i++) {
                if (s[i] != 'W') {
                    if (i <= x) upd(i, q(0, i - 1) + 1);
                    else upd(i, q(i - x, i - 1) + 1);
                }
            }
            if (q(n + 1, n + 1) == 1000000000) cout << -1 << "\n";
            else { 
                cout << q(n + 1, n + 1) << "\n";
                b = 'P';
            }
        } else {
            upd(n + 1, 0);
            for (int i = n; i >= 0; i--) {
                // cout << i;
                if (s[i] != 'W') {
                    if (n - i + 1 <= x) upd(i, q(i + 1, n + 1) + 1);
                    else upd(i, q(i + 1, i + x) + 1);
                    // cout << " " << q(i, i); 
                }
                // cout << "\n";
            }
            if (q(0, 0) == 1000000000) cout << -1 << "\n";
            else {
                cout << q(0, 0) << "\n";
                b = 'L';
            }
        }
    }
}