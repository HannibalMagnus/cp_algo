#include <iostream>

using namespace std;

char tab[2137][2137];
int up[2137][2137], lft[2137][2137];
int dp[2137][2137];

int main() {
    int n, m, k;
    scanf("%d%d%d", &n, &m, &k);
    for (int i = 0; i < n; i++) {
        scanf ("%c", &tab[2007][2007]);
        for (int j = 0; j < m; j++) {
            scanf("%c", &tab[i][j]);
            if (tab[i][j] == '.') {
                if (i > 0)up[i][j] = up[i - 1][j];
                if (j > 0)lft[i][j] = lft[i][j - 1];
            } else {
                up[i][j] = i;
                lft[i][j] = j;
            }
        }
    }
    cerr << "\n\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) cerr << up[i][j] << " ";
        cerr << "\n";
    }
    cerr << "\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) cerr << lft[i][j] << " ";
        cerr << "\n";
    }
    dp[0][0] = k;
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) if (tab[i][j] != '.') {
        if (i > 0) {
            if (tab[up[i-1][j]][j] == 'D') dp[i][j] = (dp[up[i-1][j]][j] + 1) / 2;
            else dp[i][j] = dp[up[i-1][j]][j] / 2;
        }
        if (j > 0) {
            if (tab[i][lft[i][j-1]] == 'P') dp[i][j] += (dp[i][lft[i][j-1]] + 1) / 2;
            else dp[i][j] += dp[i][lft[i][j-1]];
        }
    }
    cerr << "\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) cerr << dp[i][j] << " ";
        cerr << "\n";
    }
    int scr;
    if (tab[up[n-1][m-1]][m-1] == 'D') scr = (dp[up[n-1][m-1]][m-1] + 1) / 2;
    else scr = dp[up[n-1][m-1]][m-1] / 2;
    printf("%d\n",scr);
}