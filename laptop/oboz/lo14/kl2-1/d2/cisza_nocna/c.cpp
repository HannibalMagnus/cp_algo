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
#define maxn 2'000
typedef long long ll;
typedef long double ld;

int arr[maxn + 5];

int scr(vector <int> perm, int n, int k) {
    vector <int> temp;
    for (int i = 1; i <= n; i++) temp.push_back(arr[i]);
    int res = 0;
    for (int i = 0; i < k; i++) {
        int ind = perm[i] - 1;
        res += temp[ind];
        temp[(ind - 2 + n) % n] += temp[(ind - 1 + n) % n];
        temp[(ind - 1 + n) % n] = 0;
        temp[(ind + 2) % n] += temp[(ind + 1) % n];
        temp[(ind + 1) % n] = 0;
    }
    return res;
}

void solve() {
    int n, k;
    scanf("%d%d", &n, &k);
    for (int i = 1; i <= n; i++) scanf("%d", &arr[i]);
    vector <int> perm;
    for (int i = 1; i <= n; i++) perm.push_back(i);
    int res = 0;
    do {
        res = max(res, scr(perm, n, k));
    } while (next_permutation(all(perm)));
    printf("%d\n", res);
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //scanf("%d", &t);
    while (t--) solve();
}