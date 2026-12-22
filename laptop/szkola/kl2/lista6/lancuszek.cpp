#include <iostream>
#include <bitset>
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
template<class A, class B, class C>
ostream& operator<<(ostream& o, const tuple<A, B, C>& t) {
    return o << '(' << get<0>(t) << ", " << get<1>(t) << ", " << get<2>(t) << ')';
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
#define decrease(x) x,vector<x>,greater<x>
#define maxn 10'000
typedef long long ll;
typedef long double ld;

const int max_length = 17;

int cnt[max_length + 3][1 << (max_length + 3)];
int exists[max_length + 3];

void find_starting(string &s) {
    int n = s.size() - 2;
    for (int k = 1; k <= max_length; k++) {
        if (k > n) break;
        int prev = 0;
        for (int i = 1; i < k; i++) {
            prev <<= 1;
            prev += s[i] - '0';
        }
        for (int i = k; i <= n; i++) {
            prev &= ~(1 << (k - 1));
            prev <<= 1;
            prev += s[i] - '0';
            if (cnt[k][prev] == 0) exists[k]++;
            cnt[k][prev]++;
            // debug(i, k, prev);
        }
    }
}

int query() {
    for (int i = 1; i <= max_length; i++)
     if (exists[i] < (1 << i))
     return i;
    asrt(false);
    return -1;
}

void update(string &s, int x) {
    int n = s.size() - 2;
    auto find_substr = [&](int k) {
        int prev = 0;
        vector <int> scr;
        int start = max(x - k + 1, 1);
        for (int i = start; i < start + k - 1; i++) {
            prev <<= 1;
            prev += s[i] - '0';
        }
        for (int i = start + k - 1; i < x + k; i++) {
            if (i > n) break;
            prev &= ~(1 << (k - 1));
            prev <<= 1;
            prev += s[i] - '0';
            scr.push_back(prev);
        }
        return scr;
    };
    for (int k = 1; k <= max_length; k++) {
        if (k > n) break;
        auto v = find_substr(k);
        for (auto i: v) {
            cnt[k][i]--;
            if (cnt[k][i] == 0) exists[k]--;
        }
    }
    s[x] = 1 - (s[x] - '0') + '0';
    for (int k = 1; k <= max_length; k++) {
        if (k > n) break;
        auto v = find_substr(k);
        for (auto i: v) {
            cnt[k][i]++;
            if (cnt[k][i] == 1) exists[k]++;
        }
    }
}

void solve() {
    int n, q;
    cin >> n >> q;
    string s;
    cin >> s;
    s = ' ' + s + ' ';
    find_starting(s);
    cout << query() << "\n";
    while (q--) {
        int x;
        cin >> x;
        update(s, x);
        cout << query() << "\n";
    }
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //scanf("%d", &t);
    while (t--) solve();
}
