#include <iostream>

using namespace std;

const int base = 1 << 19;
int tree[base << 1];

void upd(int v, int x) {
    v += base;
    tree[v] = x;
    v>>1;
    while (v >= 0) {
        tree[v] = tree[v / 2] + tree[v / 2 + 1];
        v>>1;
    }
}

int sm(int a, int b) {
    int v = 0;
    a += base;
    b += base;
    while (a <= b) {
        if (a % 2 == 1) v+=tree[a];
        if (b % 2 == 0) v+=tree[b];
        a = (a + 1) >> 1;
        b = (b - 1) >> 1;
    }
    return v;
}

int main() {
    int n, q;
    cin >> n >> q;
    string s;
    cin >> s;
    s = ' ' + s + ' ';
    for (int i=1; i<=n; i++) {
        if (s[i]=='b') upd(i, 1);
    }
    while (q--) {
        char c;
        cin >> c;
        if (c == 'Z') {
            int x;
            cin >> x;
            s[x] += (2 * (s[x] - 'a') - 1) * -1;
        } else {
            int a, b, c=0;
            cin >> a >> b;
            for (int i = a; i <= b; i++) {
                if (s[i] == 'a') c += sm(a, i-1);
            }
            cout << c << "\n";
        }
    }
}