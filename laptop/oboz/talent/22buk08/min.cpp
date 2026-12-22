#include <iostream>

using namespace std;

int tab[300005][8];

int main() {
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> tab[i][j];
        }
    }
    int mx = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int mn = 1e9;
            for (int k = 0; k < m; k++) mn = min(mn, max(tab[i][k], tab[j][k]));
            mx = max(mx, mn);
        }
    }
    cout << mx;
}