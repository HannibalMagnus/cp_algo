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
// #define DEBUG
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

int arr[maxn + 5];
int diffs[maxn + 5];
int scr_arr[maxn + 5];
int min_ind[10];
bool is[maxn + 5];

bool check(vector <int> &perm, int n) {
    for (int i = 1; i <= n; i++) is[i] = false;
    int k = perm.size();
    for (int i: perm) {
        int mn = 0;
        while (is[++mn])
         if (mn >= n)
         return false;
        is[mn] = true;
        int ind = min_ind[i];
        scr_arr[ind] = mn;
        debug(i, mn, ind);
        for (int j = ind - k; j >= 1; j -= k) {
            scr_arr[j] = scr_arr[j + k] - diffs[j];
            debug(j, scr_arr[j]);
            if (scr_arr[j] < 1 || scr_arr[j] > n) return false;
            if (is[scr_arr[j]]) return false;
            is[scr_arr[j]] = true;
        }
        for (int j = ind; j + k <= n; j += k) {
            scr_arr[j + k] = scr_arr[j] + diffs[j];
            debug(j + k, scr_arr[j + k]);
            if (scr_arr[j + k] < 1 || scr_arr[j + k] > n) return false;
            if (is[scr_arr[j + k]]) return false;
            is[scr_arr[j + k]] = true;
        }
    }
    int sum = 0;
    for (int i = 1; i < k; i++) sum += scr_arr[i];
    for (int i = k; i <= n; i++) {
        sum += scr_arr[i] - scr_arr[i - k];
        if (sum != arr[i - k + 1]) return false;
    }
    return true;
}

vector <vector <int> > answers;

void solve() {
    int n, k;
    scanf("%d%d", &n, &k);
    for (int i = 1; i <= n - k + 1; i++) {
        scanf("%d", &arr[i]);
        diffs[i - 1] = arr[i] - arr[i - 1];
    }
    for (int i = 1; i <= k; i++) {
        int sum = 0;
        pair <int, int> mn = {0, i};
        for (int j = i; j <= n - k; j += k) {
            sum += diffs[j];
            mn = min(mn, {sum, j + k});
        }
        min_ind[i] = mn.second;
    }
    // for (int i = 1; i <= k; i++) debug(min_ind[i]);
    vector <int> perm_k;
    for (int i = 1; i <= k; i++) perm_k.push_back(i);
    do {
        debug(perm_k);
        if (check(perm_k, n)) {
            vector <int> res;
            for (int i = 1; i <= n; i++)
             res.push_back(scr_arr[i]);
            answers.push_back(res);
        }
    } while (next_permutation(all(perm_k)));
    printf("%ld\n", answers.size());
    sort(all(answers));
    for (auto v: answers) {
        for (auto i: v)
         printf("%d ", i);
        printf("\n");
    }
    for (int i = 0; i <= n; i++) scr_arr[i] = arr[i] = diffs[i] = is[i] = 0;
    for (int i = 0; i <= k; i++) min_ind[i] = 0;
    answers.resize(0);
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    scanf("%d", &t);
    while (t--) solve();
}
