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

template <class A, class B>
ostream& operator<<(ostream& o, const pair<A, B>& p) {
    return o << '(' << p.first << ", " << p.second << ')';
}
template <class X>
auto operator>>(ostream& o, const X& x) -> decltype(x.end(), o) {
    o << '{';
    int i = 0;
    for (const auto& e : x) {
        o << (", ") + 2 * !i++ << e;
    }
    return o << '}';
}
template <class T>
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
#define fastio() cin.tie(0); cout.tie(0);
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
#define maxn 1'000'000
typedef unsigned long long ull;
typedef long double ld;
typedef long long ll;

unordered_map <ll, unordered_map <ll, int> > hash_count;
unordered_map <ll, unordered_map <ll, pair <bool, int> > > hash_used;

const int p = 29;
ll hash1[10 * maxn + 10];
ll hash2[10 * maxn + 10];

ll pow(ll a, ll b, ll mod) {
    if (b == 0) return 1;
    ll c = pow(a, b / 2, mod);
    c = (c * c) % mod;
    return (b & 1)? (c * a) % mod : c;
}

void make_hash(string &s, int l, int r) {
    for (int i = l; i <= r; i++) {
        hash1[i] = ((s[i] - 'a' + 1) * pow(p, i - 1, mod7)) % mod7;
        hash1[i] = (hash1[i] + hash1[i - 1]) % mod7;
        hash2[i] = ((s[i] - 'a' + 1) * pow(p, i - 1, mod9)) % mod9;
        hash2[i] = (hash2[i] + hash2[i - 1]) % mod9;
    }
}

pair <ll, ll> get_hash(int l, int r) {
    ll p7 = pow(p, l - 1, mod7), p9 = pow(p, l - 1, mod9);
    ll scr1 = hash1[r] - hash1[l - 1] + mod7;
    scr1 = (scr1 * pow(p7, mod7 - 2, mod7)) % mod7;
    ll scr2 = hash2[r] - hash2[l - 1] + mod9;
    scr2 = (scr2 * pow(p9, mod9 - 2, mod9)) % mod9;
    return {scr1, scr2};
}

char choose_letter(pair <ll, ll> hashes, int k) {
    auto [h1, h2] = hashes;
    pair <int, int> mx = {0, 0};
    for (int i = 0; i < 26; i++) {
        h1 += pow(p, k, mod7);
        h2 += pow(p, k, mod9);
        h1 %= mod7; h2 %= mod9;
        int x = hash_count[h1][h2];
        mx = max(mx, {x, -i});
        debug(h1, h2, x, mx);
    }
    return 'a' - mx.second;
}



void solve() {
    fastio();
    int n, k, a, b;
    scanf("%d%d%d%d", &n, &k, &a, &b);
    string s;
    cin >> s;
    s = '#' + s;
    make_hash(s, 1, n);
    for (int i = 1; i <= n - k; i++) {
        auto [h1, h2] = get_hash(i, i + k);
        hash_count[h1][h2]++;
    }
    debug(hash_count);
    string added;
    int start;
    while (true) {
        auto [h1, h2] = get_hash(n + added.size() - k + 1, n + added.size());
        if (hash_used[h1][h2].first) {
            start = hash_used[h1][h2].second;
            break;
        }
        hash_used[h1][h2] = {true, added.size()};
        char c = choose_letter({h1, h2}, k);
        debug(c, h1, h2, added.size());
        added += c;
        s += c;
        make_hash(s, n + added.size(), n + added.size());
        debug(hash1[n + added.size() - 1], hash1[n + added.size()]);
    }
    b -= n + 1 + start;
    a -= n + 1 + start;
    debug(a, b, start);
    string cycle = added.substr(start);
    // cerr >> added << "\n" >> cycle << "\n"; 
    while (a < 0 && a <= b) {
        printf("%c", added[start + a]);
        a++;
    }
    for (int i = a; i <= b; i++) printf("%c", cycle[i % cycle.size()]);
    printf("\n");
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    while (t--) solve();
}
