#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int tab[1002];
bool isGreater[1002];

vector <int> bits;
int dp[2000006];
int komp[30][500];
bool is[30];

int popcount(int n) {
    int x = 1, scr = 0;
    while (x <= n) {
        if (x & n) scr++;
        x <<= 1;
    }
    return scr;
}

bool comp(int a, int b) {
    if (popcount(a) < popcount(b)) return true;
    if (a < b) return true;
    return false;
}

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        int n, m, k;
        scanf("%d%d%d", &n, &m, &k);
        if (n == 1) {
            for (int i = 0; i < k; i++) {
                scanf("%d", &tab[i]);
            }
            for (int i = 1; i < m; i++) {
                for (int j = 0; j < k; j++) {
                    int temp;
                    scanf("%d", &temp);
                    if (temp >= tab[j]) isGreater[j] = true;
                }
            }
            bool allGreater = true;
            for (int i = 0; i < k; i++) allGreater = allGreater && isGreater[i];
            if (allGreater) printf("NIE\n");
            else printf("TAK\n");
            //clean up
            for (int i = 0; i < k; i++) isGreater[i] = false;
        } else {
            for (int i = 1; i < (1 << m); i++) bits.push_back(i);
            sort(bits.begin(), bits.end(), comp);
            for (int i = 0; i < m; i++) for (int j = 0; j < k; j++) scanf("%d", &komp[i][j]);
            for (int i = 0; i < k; i++) {
                int comb = 0;
                for (int j = 1; j < m; j++) if (!is[j]) if (komp[0][j] > komp[i][j]) {
                    comb += (1 << j);
                }
                dp[comb] = 1;
                printf("%d ", comb); 
                for (auto j: bits) if (dp[j]) {
                    if (dp[j | comb]) dp[j | comb] = min(dp[j | comb], dp[j] + 1);
                    else dp[j | comb] = dp[j] + 1;
                    printf("[%d %d %d] ", comb | j, dp[j], dp[comb | j]);
                }
                printf("\n");
            }
            for (auto j: bits) printf("%d ", dp[j]);
            printf("\n");
            if (dp[(1 << m) - 1] && dp[(1 << m) - 1] <= n) printf("TAK\n");
            else printf("NIE\n");
            //clean up
            bits.resize(0);
            for (int i = 0; i < (1 << m); i++) dp[i] = 0;
            for (int i = 0; i < m; i++) is[i] = 0;
        }
    }
}