#include <iostream>

using namespace std;

int unifind[200005];

int find(int x) {
    if (unifind[x] == x) return x;
    return unifind[x] = find(unifind[x]);
}

void uni(int a, int b) {
    unifind[find(a)] = find(b);
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n, q;
        cin >> n >> q;
        for (int i = 1; i <= n; i++) {
            unifind[i] = i;
        }
        while (q--) {
            int type, a, b;
            cin >> type >> a >> b;
            if (type == 1) {
                uni(a, b);
            } else {
                if (find(a) == find(b)) {
                    cout << "YES\n";
                } else {
                    cout << "NO\n";
                }
            }
        }
    }
}