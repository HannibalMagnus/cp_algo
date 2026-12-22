#include <iostream>
#define mod 1000000007
typedef long long ll;

using namespace std;

ll gcd(ll x, ll y) {return (y == 0) ? x : gcd(y, x % y);}

class ulamek {
    public:
    ll mian, licz;
    ulamek(ll set_licz, ll set_mian) {
        mian = set_mian;
        licz = set_licz;
    }
    ulamek rev() {
        return ulamek(mian, licz);
    }
};

ulamek add(ulamek a, ulamek b) {
    a.licz *= b.mian / gcd(a.mian, b.mian);
    b.licz *= a.mian / gcd(a.mian, b.mian);
    a.mian *= b.mian / gcd(a.mian, b.mian);
    return ulamek((a.licz + b.licz) % mod, a.mian % mod);
}

int arr[1000006];

ulamek ans(int l, int r) {
    // cerr << '"' << l << "'" << r;
    return (l == r) ? ulamek(arr[l], 1) : add(ulamek(arr[l], 1), ans(l + 1, r).rev());
}

pair<int, int> answers[1000006];

int main() {
    int n, q;
    scanf("%d%d", &n, &q);
    bool b = true;
    for (int i = 1; i <= n; i++) {
        scanf("%d", &arr[i]);
        if (arr[i] != 1) b = false;
    }
    if (b) {
        for (int i = 1; i <= n; i++) answers[i].first = -1;
        while (q--) {
            int l, r;
            scanf("%d%d", &l, &r);
            r -= l - 1;
            l = 1;
            if (answers[r].first == -1) {
                auto x = ans(l, r);
                answers[r] = {x.licz, x.mian}; 
            }
            printf("%d %d\n", answers[r].first, answers[r].second);
        }
    } else {
        while (q--) {
            int l, r;
            scanf("%d%d", &l, &r);
            // cerr << '`';
            auto x = ans(l, r);
            printf("%d %d\n", x.licz, x.mian);
        }
    }
}