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
#define maxn 25'000
typedef long long ll;
typedef long double ld;

// tuple <ll, ll, ll, ll> psoms(vector <int> v) {
//     if (v.size() == 0) return {0, 0, 0, 0};
//     if (v.size() == 1) return {v[0], v[0], v[0], v[0]};
//     vector <int> v1, v2;
//     for (int i = 0; i < v.size() / 2; i++) v1.push_back(v[i]);
//     for (int i = v.size() / 2; i < v.size(); i++) v2.push_back(v[i]);
//     auto [psoms1, pre1, suf1, sum1] = psoms(v1);
//     auto [psoms2, pre2, suf2, sum2] = psoms(v2);
//     ll psoms0 = max({psoms1, psoms2, suf1 + pre2});
//     ll pre0 = max(pre1, sum1 + pre2);
//     ll suf0 = max(suf2, suf1 + sum2);
//     ll sum0 = sum1 + sum2;
//     return {psoms0, pre0, suf0, sum0};
// }

int arr[maxn + 5];
int scr_arr[maxn + 5];

void fill(int n, int k) {
    int sum = 0;
    for (int i = 1; i < k; i++) sum += scr_arr[i];
    for (int i = k; i <= n; i++) {
        scr_arr[i] = arr[i - k + 1] - sum;
        sum += scr_arr[i] - scr_arr[i - k + 1];
    }
}

bool is[maxn + 5];
void clear_is(int n) {for (int i = 1; i <= n; i++) is[scr_arr[i]] = false;}
bool check(int n) {
    for (int i = 1; i <+ n; i++) 
     if (!(1 <= scr_arr[i] && scr_arr[i] <= n))
     return false;
    for (int i = 1; i <= n; i++) is[scr_arr[i]] = true;
    for (int i = 1; i <= n; i++)
     if (!is[i]) {
        clear_is(n);
        return false;
    }
    clear_is(n);
    return true;
}

void print_arr(int n) {
    for (int i = 1; i <= n; i++) printf("%d ", scr_arr[i]);
    printf("\n");
}

int possible(int n, int k, bool print = false, int made = 0) {
    if (made == k - 1) {
        fill(n, k);
        // for (int i = 1; i <= k; i++) printf("%d ", scr_arr[i]);
        // printf("\n");
        if (check(n)) {
            if (print) print_arr(n);
            return 1;
        }
        return 0;
    }
    int scr = 0;
    for (int i = 1; i <= n; i++) {
        scr_arr[made + 1] = i;
        scr += possible(n, k, print, made + 1);
    }
    return scr;
}

void clear(int n) {
    for (int i = 1; i <= n; i++)
     arr[i] = scr_arr[i] = 0;
}

void solve() {
    int n, k;
    scanf("%d%d", &n, &k);
    for (int i = 1; i <= n - k + 1; i++) scanf("%d", &arr[i]);
    printf("%d\n", possible(n, k));
    possible(n, k, true);
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    scanf("%d", &t);
    while (t--) solve();
}
