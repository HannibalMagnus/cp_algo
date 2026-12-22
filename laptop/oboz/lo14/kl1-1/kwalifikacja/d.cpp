#include <iostream>
#include <unordered_map>

using namespace std;

int tab[1000006];
unordered_map <int, int> delta;

int main() {
    ios_base::sync_with_stdio(false);
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d", &tab[i]);
    int tail = 0, bad = 0, mx = 0;
    for (int head = 0; head < n; head++) {
        int x = ++delta[tab[head]];
        if (x == 2) bad++;
        while (bad > 0) {
            int x = --delta[tab[tail]];
            if (x == 1) bad--;
            tail++;
        }
        mx = max(mx, head - tail + 1);
    }
    printf("%d\n", mx);
}