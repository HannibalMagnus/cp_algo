#include <iostream>
#include <map>
typedef long long ll;

using namespace std;

struct number {
    int k;
    int fours;
    int sevens;
    number(int set_k = 0, int set_fours = 0, int set_sevens = 0) {
        k = set_k;
        fours = set_fours;
        sevens = set_sevens;
    }
};

// struct compare_number {
//     bool operator()(const number &a, const number &b) {
//         if (a.k < b.k) return true;
//         if (a.k > b.k) return false;
//         if (a.fours < b.fours) return true;
//         if (a.fours > b.fours) return false;
//         if (a.sevens < b.sevens) return true;
//         return false;
//     }
// };

number add_digit(number x, int d) {
    x.k++;
    if (d == 4) x.fours++;
    if (d == 7) x.sevens++;
    return x;
}

ll dp[100][100][100];

void push_out(number x) {
    for (int d = 0; d < 10; d++) {
        auto y = add_digit(x, d);
        dp[y.k][y.fours][y.sevens] += dp[x.k][x.fours][x.sevens];
    }
}

void set_dp(int k) {
    dp[0][0][0] = 1;
    for (int i = 0; i < k; i++)
     for (int j = 0; j <= i; j++)
     for (int s = 0; s <= i; s++)
     push_out(number(i, j, s));
}

ll scr_(string s) {
    ll scr = 0;
    int fours = 0, sevens = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        for (int j = 0; j <= (int)s.size(); j++)
         for (int k = 0; k <= j + fours - sevens; k++) {
            // cerr << () << " " << i << " " << j << " " << k << "\n";
            if (k < j + fours - sevens) scr += (s[i] - '0') * dp[s.size() - i - 1][j][k];
            else if (s[i] >= '5') scr += dp[s.size() - i - 1][j][k];
        }
        if (s[i] == '4') fours++;
        if (s[i] == '7') sevens++;
    }
    return scr;
}

ll get_dp(ll x) {
    if (x == 0) return 0;
    return scr_(to_string(x + 1));
}

int main() {
    set_dp(20);
    ll a, b;
    scanf("%lld%lld", &a, &b);
    ll scr = get_dp(b) - get_dp(a - 1);
    if (scr == 5) printf("%lld|%lld\n", a, b);
    else printf("%lld\n", scr);
    return 0;
}