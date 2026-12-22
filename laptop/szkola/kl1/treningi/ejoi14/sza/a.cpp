#include <iostream>
#include <set>

using namespace std;

typedef long long ll;

ll aples[500005];
ll psum[500005];
set <ll> beg, unbeg;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int n;
    ll k;
    scanf("%d%lld", &n, &k);
    for (int i = 1; i <= n; i++) {
        scanf("%lld", &aples[i]);
    }
    for (int i = 1; i <= n; i++) {
        psum[i] = aples[i] + psum[i - 1];
    }
    ll mn = abs(k - aples[1]);
    beg.insert(0);
    unbeg.insert(0);
    for (int i = 1; i <= n; i++) {
        printf("%d %lld %lld %lld----------------\n", i, psum[i], psum[i] - k, k - psum[i]);
        for (auto j: beg) printf("%lld ", j);
        printf("\n");
        for (auto j: unbeg) printf("%lld ", j);
        printf("\n");
        ll x = *beg.lower_bound(psum[i] - k);
        mn = min(mn, abs(psum[i] - x - k));
        printf("%lld %lld\n", mn, x);
        x = -(*unbeg.lower_bound(k - psum[i]));
        mn = min(mn, abs(psum[i] - x - k));
        printf("%lld %lld\n", mn, -x);
        beg.insert(psum[i]);
        unbeg.insert(-psum[i]);
        // ll x = *beg.lower_bound(psum[i] - k);
        // mn = min(mn, abs(psum[i] - x));
        // printf("%lld %lld\n", mn, x);
        // x = -*beg.upper_bound(k - psum[i]);
        // mn = min(mn, abs(psum[i] - x));
        // printf("%lld %lld\n", mn, x);
        // beg.insert(psum[i]);
    }
    printf("%lld\n", mn);
}