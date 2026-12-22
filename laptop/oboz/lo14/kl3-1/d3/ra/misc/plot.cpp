#include <bits/stdc++.h>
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
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#endif
#ifdef LOCAL
#define asrt(x) if (!(x)) { cerr << "Assertion failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define asrt(x)
#endif
#define pii pair<int,int>
#define inf 1'000'000'000
#define llinf 2'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define rev(x) x.rbegin(),x.rend()
#define decrease(x) x,vector<x>,greater<x>
#define bits(x) ((x==0)?0:32-__builtin_clz(x))
#define arrsize(x) (sizeof(x)/sizeof(x[0]))
#define maxn
typedef long long ll;
typedef long double ld;

int arr[200][200];

void solve(string s) {
    for (int k = 2; k < 100; k++) {
        for (int i = 0; i < s.size(); i++)
         for (int h = 0; h < k; h++)
         arr[i][h] = -1;
        int height = 0;
        int d = 1;
        for (int i = 0; i < s.size(); i++) {
            arr[i][height] = i;
            if (height == 0) d = 1;
            else if (height == k - 1) d = -1;
            height += d;
        }
        vector <int> order;
        for (int h = 0; h < k; h++)
         for (int i = 0; i < s.size(); i++) {
            if (arr[i][h] != -1)
             order.push_back(arr[i][h]);
        }
        string s2;
        s2.resize(s.size());
        debug(order);
        for (int i = 0; i < s.size(); i++)
         s2[order[i]] = s[i];
        cout << s2 << endl;
    }
}

signed main() {
    string s = "KZAROAKAYTGDPA";
    int k = 4;
    for (int i = 0; i < s.size(); i++)
        for (int h = 0; h < k; h++)
        arr[i][h] = -1;
    int height = 0;
    int d = 1;
    for (int i = 0; i < s.size(); i++) {
        arr[i][height] = i;
        if (height == 0) d = 1;
        else if (height == k - 1) d = -1;
        height += d;
    }
    string order;
    for (int h = 0; h < k; h++)
        for (int i = 0; i < s.size(); i++) {
        if (arr[i][h] != -1)
            order.push_back(arr[i][h]);
    }
    string res;
    res.resize(s.size());
    for (int i = 0; i < s.size(); i++)
     res[order[i]] = s[i];
    cout << res << endl;
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    string s2;
    getline(cin, s2);
    while (t--) solve(s2);
}
