#include <iostream>
#include <algorithm>
typedef long long ll;

using namespace std;

// 0:0001
// 1:0010
// 2:0100
// 3:1000
// 4:1010
// 5:1001
// 6:0101
// 7:0000
ll dp[10][200005];
int tab[200005][4];

ll tab0(int x) {return tab[x][3];}
ll tab1(int x) {return tab[x][2];}
ll tab2(int x) {return tab[x][1];}
ll tab3(int x) {return tab[x][0];}
ll tab4(int x) {return tab[x][0]+tab[x][2];}
ll tab5(int x) {return tab[x][0]+tab[x][3];}
ll tab6(int x) {return tab[x][1]+tab[x][3];}

int main() {
    int n;
    scanf("%d", &n);
    for (int j = 0; j < 4; j++) for (int i = 1; i <= n; i++) scanf("%d", &tab[i][j]);
    for (int i = 1; i <= n; i++) {
        dp[0][i] = tab0(i) + max({dp[1][i-1], dp[2][i-1], dp[3][i-1], dp[4][i-1], dp[7][i-1]});
        dp[1][i] = tab1(i) + max({dp[0][i-1], dp[2][i - 1], dp[3][i - 1], dp[5][i-1], dp[6][i-1], dp[7][i-1]});
        dp[2][i] = tab2(i) + max({dp[0][i-1], dp[1][i - 1], dp[3][i - 1], dp[4][i-1], dp[5][i-1], dp[7][i-1]});
        dp[3][i] = tab3(i) + max({dp[0][i-1], dp[1][i-1], dp[2][i-1], dp[6][i-1], dp[7][i-1]});
        dp[4][i] = tab4(i) + max({dp[0][i-1], dp[2][i-1], dp[6][i-1], dp[7][i-1]});
        dp[5][i] = tab5(i) + max({dp[1][i-1], dp[2][i-1], dp[7][i-1]});
        dp[6][i] = tab6(i) + max({dp[1][i-1], dp[3][i-1], dp[4][i-1], dp[7][i-1]});
        dp[7][i] = max({dp[0][i-1], dp[1][i-1], dp[2][i-1], dp[3][i-1], dp[4][i-1], dp[5][i-1], dp[6][i-1], dp[7][i-1]});
    }
    // for (int i = 0; i <= 6; i++) {
    //     for (int j = 1; j <= n; j++) printf("%lld ", dp[i][j]);
    //     printf("\n");
    // }
    printf("%lld\n", max({dp[0][n], dp[1][n], dp[2][n], dp[3][n], dp[4][n], dp[5][n], dp[6][n], dp[7][n]}));
}