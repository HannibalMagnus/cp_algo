#include <iostream>
#include <cmath>
#include <algorithm>
#include <vector>
#include <queue>
#include <map>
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
auto operator<<(ostream& o, const string& s) -> decltype(o) {
    for (const auto& e : s) {
        o << e;
    }
    return o;
}
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#define asrt(x) if (!(x)) { cerr << "Assertion failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define asrt(x)
#endif
#define pii pair<int,int>
#define inf 2'000'000'000
#define llinf 8'000'000'000'000'000'000
#define mod7 694'202'137
#define mod9 1'000'696'969
#define mod 998'244'353
#define eps 0.00000000001
#define int long long
#define all(x) x.begin(),x.end()
#define rev(x) x.rbegin(),x.rend()
#define decrease(x) x,vector<x>,greater<x>
#define bits(x) ((x==0)?0:32-__builtin_clz(x))
#define maxn 500'000
typedef long long ll;
typedef long double ld;

string s;
vector <int> indexes;
map <ll, int> possible;

ll powe7[maxn + 5];
ll powe9[maxn + 5];

ll power(ll a, ll b, ll md) {
    if (a == 10) {
        if (md == mod7) return powe7[b];
        else return powe9[b];
    }
    return (b == 0)? 1 : (b & 1)? (a * power(a, b - 1, md)) % md : power((a * a) % md, b / 2, md);
}

void add_possible(int p, int n) {
    ll fact = 1, cur = 0;
    for (int i = 1; i <= n; i++) fact = (fact * i) % p;
    for (int i = 0; i < (int)s.size(); i++) cur = (cur * 10 + s[i] - '0') % p;
    debug(fact);
    ll dest = (fact - cur + p) % p;
    map <int, vector<int> > mp;
    vector <int> index1, index2;
    for (int i = 0; i < (int)indexes.size() / 2; i++) index1.push_back(indexes[i]);
    for (int i = indexes.size() / 2; i < (int)indexes.size(); i++) index2.push_back(indexes[i]);
    debug(index1, index2);
    for (int i = 0; i < power(10, index1.size(), inf); i++) {
        ll val = 0;
        int i2 = i;
        for (int j = 0; j < (int)index1.size(); j++) {
            val += (i2 % 10) * power(10, s.size() - index1[j] - 1, p);
            i2 /= 10;
            val %= p;
        }
        if (val == 962'999'986) debug(i);
        mp[val].push_back(i);
    }
    for (int i = 0; i < power(10, index2.size(), inf); i++) {
        ll val = 0;
        ll i2 = i;
        for (int j = 0; j < (int)index2.size(); j++) {
            val += (i2 % 10) * power(10, s.size() - index2[j] - 1, p);
            i2 /= 10;
            val %= p;
        }
        int val2 = (dest - val + p) % p;
        if (mp.count(val2) > 0) {
            debug(i, mp[val2], val2);
            for (auto x: mp[val2])
             possible[x + i * power(10, index1.size(), inf)]++;
        }
    }
} 

// void add_possible2(int p, int n) {
//     exit(0);
//     ll fact = 1, cur = 0;
//     for (int i = 1; i <= n; i++) fact = (fact * i) % p;
//     for (int i = 0; i < (int)s.size(); i++) cur = (cur * 10 + s[i] - '0') % p;
//     int dest = (fact - cur + p) % p;
//     unordered_map <int, int> map;
//     vector <int> index1, index2;
//     cout << index1.size() << "|" << index2.size() << "\n";
//     for (int i = 0; i < (int)indexes.size() / 2; i++) index1.push_back(indexes[i]);
//     for (int i = indexes.size() / 2; i < (int)indexes.size(); i++) index2.push_back(indexes[i]);
//     debug(index1, index2);
//     for (int i = 0; i < power(10, index1.size(), inf); i++) {
//         ll val = 0;
//         int i2 = i;
//         for (int j = 0; j < (int)index1.size(); j++) {
//             val += (i2 % 10) * power(10, s.size() - index1[j] - 1, p);
//             i2 /= 10;
//             val %= p;
//         }
//         map[val] = i;
//     }
//     for (int i = 0; i < power(10, index2.size(), inf); i++) {
//         ll val = 0;
//         int i2 = i;
//         for (int j = 0; j < (int)index2.size(); j++) {
//             val += (i2 % 10) * power(10, s.size() - index2[j] - 1, p);
//             i2 /= 10;
//             val %= p;
//         }
//         int val2 = (dest - val + p) % p;
//         if (map[val2]) {
//             debug(map[val2], i);
//             possible[map[val2] + i * power(10, index1.size(), inf)]++;
//         }
//     }
// } 

void solve() {
    cin >> s;
    for (int i = 0; i < (int)s.size(); i++) 
     if (s[i] == '?') {
        indexes.push_back(i);
        s[i] = '0';
    }
    // debug(indexes);
    ld length = 1;
    int n = 0;
    while (length + 0.1 < s.length()) length += log(++n) / log(10);
    debug(n, length);
    add_possible(mod7, n);
    // debug(possible);
    add_possible(mod9, n);
    debug(possible);
    for (auto [key, val]: possible) 
     if (val >= 2) {
        string res = to_string(key);
        res = {rev(res)};
        cout << res;
        for (int i = res.size(); i < (int)indexes.size(); i++) cout << "0";
        cout << "\n";
        indexes.clear();
        possible.clear();
        return;
    }
}

// void solve2() {
//     cin >> s;
//     for (int i = 0; i < (int)s.size(); i++) 
//      if (s[i] == '?') {
//         indexes.push_back(i);
//         s[i] = '0';
//     }
//     // debug(indexes);
//     ld length = 1;
//     int n = 0;
//     while (length + 0.1 < s.length()) length += log(++n) / log(10);
//     // debug(n, length);
//     add_possible2(mod7, n);
//     // debug(possible);
//     add_possible2(mod9, n);
//     // debug(possible);
//     add_possible2(mod, n);
//     // debug(possible);
//     for (auto [key, val]: possible) 
//      if (val == 3) {
//         string res = to_string(key);
//         int numb = 0;
//         int temp = key;
//         while (temp > 0) {
//             numb++;
//             temp /= 10;
//         }
//         res = {rev(res)};
//         cout << res;
//         for (int i = numb; i < indexes.size(); i++) cout << "0";
//         cout << "\n";
//         possible.clear();
//         return;
//     }
//     assert(false);
// }

signed main() {
    fastio();
    powe7[0] = 1;
    for (int i = 1; i < 500'000; i++) powe7[i] = (powe7[i - 1] * 10) % mod7;
    powe9[0] = 1;
    for (int i = 1; i < 500'000; i++) powe9[i] = (powe9[i - 1] * 10) % mod9;
    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }
}

