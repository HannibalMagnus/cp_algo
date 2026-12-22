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

vector <ll> v;

signed main() {
    //wczytywanie
    fastio();
    int n, k;
    cin >> n >> k;
    v.resize(n + 1);
    for (int i = 0 ; i < n ; i++) cin >> v[i];
    v[n] = llinf;
    //znajdowanie pułapu, do którego podnoszę
    sort(all(v));
    ll sum = 0;
    int val;
    for (int i = 0; i < n ; i++) {
        sum += v[i];
        if (i == n - 1 || v[i + 1] * (i + 1) > sum + k) {
            val = (sum + k) / (i + 1);
            break;
        }
    }
    //podnoszenie do pułapu
    for (int i = 0; i < n ; i++) 
     if (v[i] < val) {
        k -= val - v[i];
        v[i] = val;
    }
    //dodawanie resztek
    for (int i = 0; i < k; i++) v[i]++;
    //obliczanie wyniku
    ll scr = 1;
    for (int i = 0; i < n; i++) scr *= v[i];
    cout << scr << "\n";
}