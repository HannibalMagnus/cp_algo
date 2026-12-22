#include <iostream>
#define inf 1000000009

using namespace std;

string scans() {
    string s;
    char c;
    scanf("%c", &c);
    while (c != ' ' && c != '\n') {
        s += c;
        scanf("%c", &c);
    }
    return s;
}

int dp[2137][2137];

int main() {
    ios_base::sync_with_stdio(false);
    string s;
    s = scans();
    int n = s.size();
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) dp[i][j] = inf;
    for (int i = 0; i < n; i++) dp[i][i] = 0;
    for (int i = 1; i < n; i++) for (int j = 0; j + i < n; j++) {
        dp[j][j+i] = min(dp[j][j+i-1], dp[j+1][j+i]) + 1;
        if (s[j] == s[j+i]) dp[j][j+i] = min(dp[j][j+i], dp[j+1][j+i-1]);
    }
    printf("%d\n", n - dp[0][n - 1]);
}