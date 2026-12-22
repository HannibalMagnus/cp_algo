#include <iostream>
#include <vector>
typedef long long ll;

using namespace std;

string multiply(string num1, string num2) {
    int len1 = num1.size(), len2 = num2.size();
    if (len1 == 0 || len2 == 0)
    return "0";
    vector<int> result(len1 + len2, 0);
    int i_n1 = 0, i_n2 = 0;
    for (int i=len1-1; i>=0; i--) {
        int carry = 0, n1 = num1[i] - '0';
        i_n2 = 0;        
        for (int j=len2-1; j>=0; j--) {
            int n2 = num2[j] - '0';
            int sum = n1*n2 + result[i_n1 + i_n2] + carry;
            carry = sum/10;
            result[i_n1 + i_n2] = sum % 10;
            i_n2++;
        }
        if (carry > 0) result[i_n1 + i_n2] += carry;
        i_n1++;
    }
    int i = result.size() - 1;
    while (i>=0 && result[i] == 0) i--;
    if (i == -1) return "0";
    string s = "";
    while (i >= 0) s += std::to_string(result[i--]);
    return s;
}

string longDivision(string number, int divisor) {
    string ans;
    int idx = 0, temp = number[idx] - '0';
    while (temp < divisor) temp = temp * 10 + (number[++idx] - '0');
    while (number.size() > idx) {
        ans += (temp / divisor) + '0';
        temp = (temp % divisor) * 10 + number[++idx] - '0';
    }
    if (ans.length() == 0) return "0";
    return ans;
}

// string toString(ll x) {
//     string rev, ans;
//     while (x > 0) {
//         rev += '0' + x % 10;
//         x /= 10;
//     }
//     for (int i = rev.size() - 1; i >= 0; i--) ans += rev[i];
//     return ans;
// }

ll to_ll(string s) {
    ll mult = 1, x = 0;
    for (int i = s.size() - 1; i >= 0; i--) {
        x += mult * (s[i] - '0');
        mult *= 10;
    }
    return x;
}

ll gcd(ll a, ll b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

int main() {
    ll n, a, b;
    scanf("%lld%lld%lld", &n, &a, &b);
    ll x = gcd(a, b) - 1;
    string sa = to_string(a), sb = to_string(b);
    string sx = longDivision(multiply(sa, sb), x);
    if (x + 2 > n) printf("NIE\n");
    else printf("%lld\n", x);
}