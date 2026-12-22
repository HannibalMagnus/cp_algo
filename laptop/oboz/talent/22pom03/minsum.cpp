#include <iostream>

using namespace std;

int c[200];
int dp[5005][5005];

int main() {
    int n, m;
    cin >> n >> m;
    string s;
    cin >> s;
    for (int i = 0; i < n; i++) {
        char t;
        cin >> t;
        int x, y;
        cin >> x >> y;
        c[t] = min(x, y);
    }
    s = ' ' + s + ' ';
    for (int j = 1; j < m; j++) {
        for (int i = 1; i < m; i++) {
            if (i + j <= m) {
                //cout << i << " " << i + j << "\n";
                if (s[i] == s[i + j]) {
                    dp[i][j + i] = dp[i + 1][i + j - 1];
                    //cout << "s[i]=s[j] " << dp[i][j] << "\n";
                } else {
                    dp[i][j + i] = min(dp[i + 1][i + j] + c[ s[i] ], dp[i][i + j - 1] + c[ s[i + j] ]);
                    //cout << "s[i]!=s[j] " << dp[i + 1][i + j] + c[ s[i] ] << " " << dp[i][i + j - 1] + c[ s[i + j] ] << " " << dp[i][i + j] << "\n";
                }
            }
        }
    }
    cout << dp[1][m];
}