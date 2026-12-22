#include <iostream>

using namespace std;

float sum = 0;
bool wrk[100005];
pair <int, int> g[100005];

void dfs(int v) {
    float y = (float)g[v].second * 3 / 2;
    //cout << "dfs dla " << v << " moja pensja to " << g[v].second << " a pensja mojego przelozonego to " << y << "\n";
    if ( g[v].first != 0 ) {
        //cout << "mam przelozonego ";
        if ( g[ g[v].first ].second < y ) {
            sum += y - g[ g[v].first ].second;
            g[ g[v].first ].second = y;
            //cout << "ktory ma zmieniona pensje, suma to teraz " << sum << "\n";
            dfs(g[v].first);
        } else {
            //cout << "ktoremu pensja sie nie zmienia\n";
        }
    } else {
        //cout << "nie mam przelozonego\n";
    }
}

int main() {
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; i++) {
        cin >> g[i].first;
        wrk[ g[i].first ] = true;
        //cout << "pracownik " << g[i].first << " jest przelozonym\n";
    }
    for (int i = 1; i <= n; i++) {
        //cout << "rozpatruje i rowne " << i << "\n";
        if (!wrk[i]) {
            g[i].second=1;
            sum++;
            //cout << "```zaczynam dfs dla pracownika " << i << "\n";
            dfs(i);
            //cout << "suma to teraz " << sum << "\n";
        }
    }
    cout << (int)(k / sum);
}