#include <iostream>
#include <algorithm>
#define inf 1000000000000000000
#define mod 1000000007
typedef long long ll;

using namespace std;

const int base = 1 << 16;
class Tree {
    ll T[base << 1];
    public:
    Tree() {for (ll i = 0; i < (base << 1); i++) T[i] = 0;}
    void print_tree(ll n) {
        for (ll i = 1; i <= n; i++) cerr << T[i + base] << " ";
        cerr << "\n";
    }
    void update (ll x, ll value) {
        x += base;
        T[x] += value;
        T[x] %= mod;
        while (x > 0) {
            x >>= 1;
            T[x] = (T[2 * x] + T[2 * x + 1]) % mod;
        }
    }
    ll query(ll a, ll b) {
        a += base, b += base;
        ll sm = 0;
        while (a <= b) {
            if (a % 2 == 1) sm += T[a];
            if (b % 2 == 0) sm += T[b]; 
            sm %= mod;
            a = (a + 1) >> 1;
            b = (b - 1) >> 1;
        }
        return sm;
    }
    void prll_arr(ll n) {
        for (ll i = base + 1; i <= base + n; i++) {
            cerr << T[i] << " ";
        }
        cerr << "\n";
    }
};

ll arr[50004];
Tree dp[21];

int main() {
    ll n, k;
    scanf("%lld%lld", &n, &k);
    for (ll i = 0; i < n; i++) {
        scanf("%lld", &arr[i]);
        for (ll j = k; j > 1; j--) {
            // cerr << dp[j - 1].query(arr[i] + 1, n) << " ";
            dp[j].update(arr[i], dp[j - 1].query(arr[i] + 1, n));
        }
        // cerr << "\n";
        dp[1].update(arr[i], 1);
        // for (ll i = 1; i <= k; i++) dp[i].print_tree(n);
        // cerr << "'''''''''\n";
    }
    printf("%lld\n", dp[k].query(0, n));
    return 0;
}