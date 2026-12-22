#include <iostream>
#include <cmath>
#include <set>
typedef long long ll;
const int maxn = 100;

using namespace std;

int dp[maxn + 5][2 * maxn + 5];
int get_dp(int i, int j) { return (i < 0 || j < 0 || i >= maxn + 2 || j >= 2 * maxn + 2) ? 0 : dp[i][j]; }

void print_dp(int n) {
    printf("    ");
    for (int i = 0; i <= (int)log10(n); i++) printf(" ");
    for (int i = 0; i <= 2 * n; i++) printf("%d ", i);
    printf("\n");
    for (int i = 0; i <= n; i++) {
        printf("n %d: ", i);
        // for (int k = 0; k <= (int)log10(n - i); k++) printf(" ");
        for (int j = 0; j <= 2 * n; j++) {
            printf("%d ", dp[i][j]);
            for (int k = 0; k < (int)log10(j); k++) printf(" ");
        }
        printf("\n");
    }
}

void print_numbers(int n) {
    for (int k = 0; k < 3; k++) {
        printf("%d: ", k);
        for (int i = 0; i <= n; i++)
         for (int j = 0; j <= 2 * n; j++) {
            if (dp[i][j] == k) printf("<%d, %d> ", i, j);
        }
        printf("\n");
    }
}

int newt(int n, int k) {
    ll scr = 1;
    for (int i = k + 1; i <= n; i++) scr *= i;
    for (int i = 2; i <= n - k; i++) scr /= i;
    return scr % 3;
}

void print_sum(int n) {
    set <int> st[3];
    for (int i = 0; i <= n; i++)
     for (int j = 0; j <= 2 * n; j++)
      st[dp[i][j]].insert(i + j);
}

int main(int argc, char **argv) {
    int n;
    n = atoi(argv[1]);
    for (int i = 0; i <= n; i++) dp[i][0] = 1;

    for (int i = 0; i <= n; i++)
     for (int j = 1; j <= 2 * n; j++) {
        dp[i][j] = (get_dp(i - 1, j) + get_dp(i - 1, j - 1) + get_dp(i - 1, j - 2)) % 3;
    }
    bool nwt = false;
    if (argc > 2) {
        if (argv[2] == "dp") {
            print_dp(n);
        } else if(argv[2] == "sum") {
            print_sum(n);
        } else {
            print_numbers(n);
        }
    } else {
        print_dp(n);
    }
}