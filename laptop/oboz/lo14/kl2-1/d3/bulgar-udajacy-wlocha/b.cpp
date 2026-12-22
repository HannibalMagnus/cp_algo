#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <unordered_map>
#include <assert.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/trie_policy.hpp>
//using namespace __gnu_pbds

using namespace std;

template<class A, class B>
ostream& operator<<(ostream& o, const pair<A, B>& p) {
    return o << '(' << p.first << ", " << p.second << ')';
}
template<class T>
auto operator<<(ostream& o, const T& x) -> decltype(x.end(), o) {
    o << '{';
    int i = 0;
    for (const auto& e : x) {
        o << (", ") + 2 * !i++ << e;
    }
    return o << '}';
}
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#define asrt(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define asrt(x)
#endif
#define pii pair<int,int>
#define inf 2'000'000'000
#define llinf 8'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define bits(x) (32-__builtin_clz(x))
#define maxn 1'000'000
typedef long long ll;
typedef long double ld;

int arr[maxn + 5];

bool check(int bitmask, int n) {
    vector <int> pal_rad(n);
    auto max_rad = [&](int i) {
        // debug(i);
        int scr = 0;
        for (int j = 1; i + j < n && i - j >= 0; j++) {
            // debug(j, bitmask >> (i - j), bitmask >> (i + j));
            if (((bitmask >> (i - j)) & 1) == ((bitmask >> (i + j)) & 1)) scr++;
            else break;
        }
        return scr;
    };
    for (int i = 0; i < n; i++) pal_rad[n - i - 1] = max_rad(i);
    debug(bitmask);
    debug(pal_rad);
    for (int i = 0; i < n; i++)
     if (pal_rad[i] != arr[i])
     return false;
    return true;
}

vector <int> bitmasks;

void solve() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);
    if (n == 1) {
        if (arr[0] == 0) printf("2\n0\n1\n");
        else printf("0\n");
        return;
    }
    bool b = true;
    bool b2 = true;
    for (int i = 0; i < n / 2; i++) {
        b &= arr[i] == i;
        b2 &= arr[i] <= i;
    }
    for (int i = n - 1; i >= n / 2; i--) {
        b &= arr[i] == n - i - 1;
        b2 &= arr[i] <= n - i - 1;
    }
    if (!b2) {
        printf("0\n");
        return;
    }
    debug(b, b2);
    if (b) {
        printf("4\n");
        for (int i = 0; i < n; i++) printf("0");
        printf("\n");
        for (int i = 0; i < n; i++) printf("%d", i % 2);
        printf("\n");
        for (int i = 1; i <= n; i++) printf("%d", i % 2);
        printf("\n");
        for (int i = 0; i < n; i++) printf("1");
        printf("\n");
        return;
    }
    for (int bmask = 0; bmask < (1 << n); bmask++)
     if (check(bmask, n))
     bitmasks.push_back(bmask);
    sort(all(bitmasks));
    auto print = [&](int bmask) {
        debug(bmask);
        if (bmask == 0) {
            for (int i = 0; i < n; i++) printf("0");
            printf("\n");
        } else {
            for (int i = 0; i < n - bits(bmask); i++) printf("0");
            string s;
            while (bmask > 0) {
                s += (bmask & 1) + '0';
                bmask >>= 1;
            }
            reverse(all(s));
            for (auto c: s) printf("%c", c);
            printf("\n");
        }
    };
    asrt(bitmasks.size() == 4 || bitmasks.size() == 0);
    printf("%ld\n", bitmasks.size());
    for (auto bmask : bitmasks)
     print(bmask);
    bitmasks.resize(0);
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    scanf("%d", &t);
    while (t--) solve();
}