#include <iostream>
#include <algorithm>
typedef long long ll;

using namespace std;

struct psoms {
    ll max_pre;
    ll max_suf;
    ll sum;
    ll psoms_val;
    psoms(ll x = 0) {
        max_pre = max_suf = sum = psoms_val = x;
    }
};
psoms add(psoms x, psoms y) {
    x.psoms_val = max({x.psoms_val, y.psoms_val, x.max_suf + y.max_pre});
    x.max_pre = max(x.max_pre, x.sum + y.max_pre);
    x.max_suf = max(y.max_suf, y.sum + x.max_suf);
    x.sum += y.sum;
    return x;
}

const ll base = 1 << 20;
class Tree {
    psoms T[base << 1];
    ll a, b;
    psoms que(ll low = 0, ll high = base - 1, ll u = 1) {
        if (low > b || high < a) return psoms();
        if (low >= a && high <= b) return T[u];
        return add(que(low, (low + high) / 2, 2 * u), que((low + high) / 2 + 1, high, 2 * u + 1));
    }
    public:
    void update(ll x, ll val) {
        x += base;
        T[x] = psoms(val);
        while (x > 0) {
            x >>= 1;
            T[x] = add(T[2 * x], T[2 * x + 1]);
        }
    }
    ll query(ll left, ll right) {
        a = left, b = right;
        return que().psoms_val;
    }
};

Tree t;

int main() {
    ll n;
    scanf("%lld", &n);
    for (ll i = 1; i <= n; i++) {
        ll temp;
        scanf("%lld", &temp);
        t.update(i, temp);
    }
    ll q;
    scanf("%lld", &q);
    for (ll i = 1; i <= q; i++) {
        char type;
        cin >> type;
        if (type == 'Q') {
            ll a, b;
            scanf("%lld%lld", &a, &b);
            printf("%lld\n", t.query(a, b));
        } else {
            ll x, val;
            scanf("%lld%lld", &x, &val);
            t.update(x, val);
        }
    }
}
