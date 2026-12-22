#include <iostream>
#define maxn 100'000

using namespace std;

int pos1[maxn + 10];
int pos2[maxn + 10];

void solve() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) scanf("%d", &pos1[i]);
    for (int i = 1; i <= n; i++) scanf("%d", &pos2[i]);
    int scr = 0;
    for (int i = 1; i <= n; i++) scr ^= (pos2[i] - pos1[i] - 1);
    printf((scr != 0)? "TAK\n": "NIE\n");
}

int main() {
    int q;
    scanf("%d", &q);
    while (q--) solve();
}