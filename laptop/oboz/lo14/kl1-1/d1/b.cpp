#include <iostream>
#include <queue>
#include <vector>
typedef long long ll;

using namespace std;

pair <int, int> tab[420];

//bit stuff
int popcount(int b) {
    int scr = 0;
    while (b > 0) {
        if (b % 2 == 1) scr++;
        b /= 2;
    }
    return scr;
}
void bitprint(int b) {
    string s;
    while (b > 0) {
        if (b % 2 == 1) s += '1';
        else s += '0';
        b /= 2;
    }
    for (int i = s.size() - 1; i >= 0; i--) cerr << s[i];
    cerr << "\n";
}

int main() {
    int n, m;
    scanf("%d%d", &n, &m);
    for (int i = 0; i < m; i++) {
    scanf("%d%d", &tab[i].first, &tab[i].second);
    }
    int mx = 0;
    for (int i = 0; i < 1 << n; i++) {
        bool b = true;
        for(int j = 0; j < m; j++) {
            if (((1 << (tab[j].first - 1)) & i) > 0 && ((1 << (tab[j].second - 1)) & i) > 0) {
                b = false;
                break;
            }
        }
        if (b) {
            // bitprint(i);
            // cerr << bitprint(i) << " " << popcount(i) << "\n";
            mx = max(mx, popcount(i));
        }
    }
    printf("%d\n", mx);
}