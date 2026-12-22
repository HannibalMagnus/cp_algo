#include <iostream>
#include <algorithm>
#define inf 1000000009
typedef long long ll;

using namespace std;

int n, m;
int dp[3][2137][2137];
int get(int i, int j, int t) {return (i < 0 || j < 0 || t < 0 || t > 2 || i >= 2 * n || j >= m) ? inf: dp[t][i][j];}

void print_dp(int n, int m) {
    cerr << "0:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) cerr << dp[0][i][j] << " ";
        cerr << "\n";
    }
    cerr << "\n1:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) cerr << dp[1][i][j] << " ";
        cerr << "\n";
    }
    cerr << "\n2:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) cerr << dp[2][i][j] << " ";
        cerr << "\n";
    }
}

int main() {
    scanf("%d%d", &n, &m);
    dp[0][0][0] = dp[2][0][0] = 1;
    for (int i = 0; i < 2 * n; i++) {
        if (i % 2 == 1) {
            int a, b;
            scanf("%d%d", &a, &b);
            for (int j = 0; j < m; j++) if (i + j > 0) {
                // cerr << "---" << i << " " << j << " ";
                if (a <= j && b > j) dp[0][i][j] = dp[1][i][j] = dp[2][i][j] = inf;
                else {
                    dp[0][i][j] = get(i, j - 1, 0);
                    dp[1][i][j] = get(i - 1, j, 1);
                    dp[0][i][j] = min({dp[0][i][j], dp[1][i][j] + 1});
                    dp[1][i][j] = min({dp[0][i][j] + 1, dp[1][i][j]});
                }
                // cerr << dp[0][i][j] << " " << dp[1][i][j] << "\n";
            }
            for (int j =  m - 1; j >= 0; j--) if (i + j > 0) {
                if (!(a <= j && b > j)) {
                    dp[2][i][j] = get(i, j + 1, 2);
                    // cerr << ';';
                    dp[0][i][j] = min({dp[0][i][j], dp[1][i][j] + 1, dp[2][i][j] + 2});
                    dp[1][i][j] = min({dp[0][i][j] + 1, dp[1][i][j], dp[2][i][j] + 1});
                    dp[2][i][j] = min({dp[0][i][j] + 2, dp[1][i][j] + 1, dp[2][i][j]});
                }
                // cerr << '"';
            }
        } else {
            for (int j = 0; j < m; j++) if (i + j > 0) {
                // cerr << "---" << i << " " << j << " ";
                // cerr << ',';
                dp[0][i][j] = get(i, j - 1, 0);
                dp[1][i][j] = get(i - 1, j, 1);
                dp[0][i][j] = min({dp[0][i][j], dp[1][i][j] + 1});
                dp[1][i][j] = min({dp[0][i][j] + 1, dp[1][i][j]});
                // cerr << dp[0][i][j] << " " << dp[1][i][j] << "\n";
            }
            for (int j =  m - 1; j >= 0; j--) if (i + j > 0) {
                // cerr << '.';
                dp[2][i][j] = get(i, j + 1, 2);
                dp[0][i][j] = min({dp[0][i][j], dp[1][i][j] + 1});
                dp[1][i][j] = min({dp[0][i][j] + 1, dp[1][i][j], dp[2][i][j] + 1});
                dp[2][i][j] = min({dp[1][i][j] + 1, dp[2][i][j]});
            }
        }
        // cerr << "\n";
        // print_dp(i, m);
    }
    // print_dp(n * 2, m);
    int mn = inf;
    for (int i = 0; i < m; i++) mn = min(mn, dp[1][2 * n - 1][i]);
    printf("%d\n", mn);
}