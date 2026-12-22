#include <iostream>
typedef long long ll;

using namespace std;

pair <int, int> tab[1000006];

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d%d", &tab[i].first, &tab[i].second);
    int mx = 0;
    for (int i = 0; i < n; i++) {
        int mn = tab[i].first;
        int ind = i;
        while (tab[ind].second >= mn && ind < n) {
            mn = max(mn, tab[ind].first);
            ind++;
        }
        // printf("%d\n", ind);
        mx = max(mx, ind - i);
    }
    printf("%d\n", mx);
}