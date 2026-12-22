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
#define maxn 200'000
typedef long long ll;
typedef long double ld;

void solve() {
    int n;
    cin >> n;
    string s;
    cin >> s;
    s = '#' + s;
    vector <int> latest_exist(26, 0);
    for (int i = 1; i <= n; i++) {
        latest_exist[s[i] - 'a'] = i;
    }
    vector <int> cycle;
    char letter = 'z';
    for (int i = 1; i <= n; i++) {
        while (latest_exist[letter - 'a'] < i) {
            if (letter == 'a') break;
            letter--;
        }
        if (letter == s[i]) cycle.push_back(i);
    }
    debug(cycle);
    char mx_letter = s[cycle[0]];
    int mx_letter_cnt = 0;
    for (auto i: cycle) 
     if (s[i] == mx_letter)
     mx_letter_cnt++;
    debug(mx_letter, mx_letter_cnt);
    for (int i = 0; i < (int)cycle.size() / 2; i++)
     swap(s[cycle[i]], s[cycle[cycle.size() - i - 1]]);
    for (int i = 2; i <= n; i++)
     if (s[i] < s[i - 1]) {
        cout << "-1\n";
        return;
    }
    cout << cycle.size() - mx_letter_cnt << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    cin >> t;
    while (t--) solve();
}
