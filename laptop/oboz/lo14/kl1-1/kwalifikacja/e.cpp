#include <iostream>
typedef long long ll;

using namespace std;

ll n, m, k;

ll check(ll x) {
    ll scr = 0;
    for (int i = 1; i <= n; i++) {
        scr += min(x / i, m);
    }
    return scr;
}

ll check2(ll x) {
    ll scr = 0;
    for (int i = 1; i <= n; i++) {
        scr += min((x - 1) / i, m);
    }
    return scr;
}

ll bs() {
    ll l = 1, r = n * m;
    while (l < r) {
        ll mid = (l + r) / 2;
        ll c = check(mid), c2 = check2(mid);
        if (n * m - c < k && n * m - c2 >= k) {
            return mid;
        } else if (n * m - c >= k) {
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }
}

int main() {
    scanf("%lld%lld%lld", &n, &m, &k);
    printf("%lld\n", bs());
}