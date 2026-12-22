#include <iostream>

using namespace std;

pair <int, int> tab[100005];
pair <int, int> fnc[4];

int main() {
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; i++) {
        cin >> tab[i].first >> tab[i].second;
    }
    for (int i = 0; i < m; i++) {
        cin >> fnc[i].first >> fnc[i].second;
    }
}