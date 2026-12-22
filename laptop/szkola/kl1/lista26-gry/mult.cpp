#include <iostream>
#include <unordered_map>
typedef unsigned long long ull;

using namespace std;

unordered_map <ull, bool> visited;

bool win(ull n, ull x = 1) {
    if (x * 9 >= n) return true;
    if (visited[x]) return visited[x];
    bool I_can_win = false;
    for (int i = 2; i <= 9; i++) I_can_win |= !win(n, x * i);
    return visited[x] = I_can_win;
}

int main() {
    ios_base::sync_with_stdio(0);
    int q;
    scanf("%d", &q);
    while (q--) {
        ull n;
        scanf("%lld", &n);
        printf(win(n)? "TAK\n": "NIE\n");
        visited.clear();
    }
}