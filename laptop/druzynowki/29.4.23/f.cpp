#include <iostream>
typedef long long ll;

using namespace std;

int a, b;
ll dp[20];
void set_dp() {
    dp[0] = 1;
    for (int i = 1; i < 20; i++) dp[i] = 2 * dp[i - 1];
}

ll strict_dp(string s, int i) {
    if (i >= (int)s.size()) return 0;
    else if (s[i] > b) return dp[s.size() - i];
    else if (s[i] == b) return dp[s.size() - i - 1] + strict_dp(s, i + 1);
    else if (s[i] > a) return dp[s.size() - i - 1];
    else if (s[i] == a) return strict_dp(s, i + 1);
    else return 0;
}

// ll very_strict_dp(string s, int i) {
//     if (i >= (int)s.size()) return 0;
//     else if (s[i] > b) return dp[s.size() - i - 1];
//     else if (s[i] == b) return strict_dp(s, i + 1);
//     else return 0;
// }

ll get_dp(string s) {
    if (a == '0') return strict_dp(s, 0) - 1;
    return strict_dp(s, 0) + dp[s.size()] - 2;
}

int main() {
    set_dp();
    ll n;
    scanf("%lld%d%d", &n, &a, &b);
    a += 48;
    b += 48;
    printf("%lld\n", get_dp(to_string(n + 1)));
}