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
#define maxn 10'000
typedef long long ll;
typedef long double ld;

int arr[maxn + 5];

int sump_a[maxn + 5];
int sump_b[maxn + 5];

void solve() {
    int n, k, q;
    cin >> n >> k >> q;
    string s;
    cin >> s;
    s = ' ' + s + ' ';
    int a_cnt = 0, b_cnt = 0;
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
        if (arr[i] == 'A') a_cnt++;
        if (arr[i] == 'B') b_cnt++;
    }
    for (int i = 1; i <= k; i++) {
        static int x;
        cin >> x;
        if (arr[x] == 'A') a_cnt--;
        if (arr[x] == 'B') b_cnt--;
        s[i] = 'S';
        arr[i] = 0;
    }
    string s2;
    cin >> s2;
    for (char &c: s2) {
        if (c == 'A') a_cnt++;
        if (c == 'B') b_cnt++;
    }
    if (b_cnt == 0) {
        cout << "0\n";
        exit(0);
    }
    for (int i = 1; i <= n; i++) {
        sump_a[i] = sump_a[i - 1];
        sump_b[i] = sump_b[i - 1];
        if (s[i] == 'A') sump_a[i] += arr[i];
        if (s[i] == 'B') sump_b[i] += arr[i];
    }
    int scr = inf;
    for (int i = a_cnt; i + b_cnt <= n; i++)
     scr = min(scr, sump_b[i] + sump_a[n] - sump_a[i]);
    for (int i = b_cnt; i + a_cnt <= n; i++)
     scr = min(scr, sump_a[i] + sump_b[n] - sump_b[i]);
    cout << scr << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    while (t--) solve();
}
