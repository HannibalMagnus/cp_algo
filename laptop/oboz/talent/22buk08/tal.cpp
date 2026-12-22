#include <iostream>

using namespace std;

bool dp[501][501][5001];
bool water[1000][1000];

int main() {
    int r, c, m;
    cin >> r >> c >> m;
    string mov;
    for (int i = 1; i <= r; i++) {
        for (int j = 1; j <= c; j++) {
            char c;
            cin >> c;
            if (c == '.') water[i][j] = true;
            dp[i][j][0] = water[i][j];
        }
    }
    for (int i = 1; i <= r; i++) {
        for (int j = 1; j <= c; j++) cout << (int)dp[i][j][0] << " ";
        cout << "\n";
    }
    cin >> mov;
    for (int i = 1; i <= m; i++) {
        if (mov[i] = 'W') {
            for (int j = 1; j <= r; j++) {
                for (int k = 1; k <= c; k++) {
                    dp[j][k][i] = (dp[j][k - 1][i - 1] & water[j][k - 1]);
                }
            }
        } else if (mov[i] = 'S') {
            for (int j = 1; j <= r; j++) {
                for (int k = 1; k <= c; k++) {
                    dp[j][k][i] = (dp[j + 1][k][i - 1] & water[j + 1][k]);
                }
            }
        } else if (mov[i] = 'N') {
            for (int j = 1; j <= r; j++) {
                for (int k = 1; k <= c; k++) {
                    dp[j][k][i] = (dp[j - 1][k][i - 1] & water[j - 1][k]);
                }
            }
        } else if (mov[i] = 'E') {
            for (int j = 1; j <= r; j++) {
                for (int k = 1; k <= c; k++) {
                    dp[j][k][i] = (dp[j][k + 1][i - 1] & water[j][k + 1]);
                }
            }
        } else {
            for (int j = 1; j <= r; j++) {
                for (int k = 1; k <= c; k++) {
                    dp[j][k][i] == ((dp[j][k + 1][i - 1] & water[j][k + 1]) | (dp[j - 1][k][i - 1] & water[j - 1][k]) | (dp[j - 1][k][i - 1] & water[j - 1][k]) | (dp[j][k][i] = dp[j + 1][k][i - 1] & water[j + 1][k]));
                }
            }
        }
        for (int k = 1; k <= r; k++) {
            for (int j = 1; j <= c; j++) cout << (int)dp[k][j][i] << " ";
            cout << "\n";
        }
        cout << "-------------------------------\n";
    }
    int scr = 0;
    // cout << scr;
}