#include <iostream>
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
// template<class T>
// auto operator<<(ostream& o, const T& x) -> decltype(x.end(), o) {
//     o << '{';
//     int i = 0;
//     for (const auto& e : x) {
//         o << (", ") + 2 * !i++ << e;
//     }
//     return o << '}';
// }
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
// #define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define decrease(x) x,vector<x>,greater<x>
#define maxn 1'000
typedef long long ll;
typedef long double ld;

ll pow(ll a, int b, int mod) {return (b == 0)? 1 : (b & 1)? (pow(a, b - 1, mod) * a) % mod : pow((a * a) % mod7, b / 2, mod);}

string trains[maxn + 5];
pii hashes[maxn + 5];
int mx[maxn + 5];
map <pii, int> hash_count;

const int p = 29;
pii make_hash(string s) {
    ll h1 = 0, h2 = 0;
    s = {s.rbegin(), s.rend()};
    for (auto c: s) {
        h1 *= p; h2 *= p;
        h1 += c - 'a' + 1;
        h2 += c - 'a' + 1;
        h1 %= mod7; h2 %= mod9;
    }
    return {h1, h2};
}

void count_duplicates(int n) {
    for (int i = 1; i <= n; i++)
     mx[i] = max(mx[i], hash_count[hashes[i]]);
}

pii hash_swap(pair <ll,ll> hash, int i, char c1, char c2) {
    // c1 -= 'a' - 1;
    // c2 -= 'a' - 1;
    auto [h1, h2] = hash;
    h1 -= (pow(p, i, mod7) * c1) % mod7;
    h1 += pow(p, i, mod7) * c2 + mod7;
    h1 %= mod7;
    h2 -= (pow(p, i, mod9) * c1) % mod9;
    h2 += pow(p, i, mod9) * c2 + mod9;
    h2 %= mod9;
    return {h1, h2};
}

void solve() {
    int n, l, m;
    cin >> n >> l >> m;
    for (int i = 1; i <= n; i++) {
        cin >> trains[i];
        hashes[i] = make_hash(trains[i]);
        hash_count[hashes[i]]++;
        debug(hashes[i]);
    }
    count_duplicates(n);
    while (m--) {
        int p1, w1, p2, w2;
        cin >> p1 >> w1 >> p2 >> w2;
        w1--; w2--;
        debug(hashes[p1], hashes[p2], p1, p2, w1, w2);
        debug(trains[p1], trains[p2]);
        hash_count[hashes[p1]]--;
        // hashes[p1] = hash_swap(hashes[p1], w1, trains[p1][w1], trains[p2][w2]);
        // hash_count[hashes[p1]]++;
        if (p1 != p2) hash_count[hashes[p2]]--;
        // hashes[p2] = hash_swap(hashes[p2], w2, trains[p2][w2], trains[p1][w1]);
        // hash_count[hashes[p2]]++;
        char c1 = trains[p1][w1];
        char c2 = trains[p2][w2];
        trains[p1][w1] = c2;
        trains[p2][w2] = c1;
        hashes[p1] = make_hash(trains[p1]);
        hashes[p2] = make_hash(trains[p2]);
        hash_count[hashes[p1]]++;
        if (p1 != p2) hash_count[hashes[p2]]++;
        debug(hashes[p1], hashes[p2]);
        debug(trains[p1], trains[p2]);
        asrt(hashes[p1] == make_hash(trains[p1]));
        asrt(hashes[p2] == make_hash(trains[p2]));
        count_duplicates(n);
        debug();
    }
    for (int i = 1; i <= n; i++) cout << mx[i] << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //scanf("%d", &t);
    while (t--) solve();
}
