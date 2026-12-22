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
#undef DEBUG
#ifdef DEBUG
#define fastio()
#define debug(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << '\n'
#define asrt(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() cin.tie(0); cout.tie(0);
#define debug(...)
#define asrt(x)
#endif
#define pii pair<ll,ll>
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

unordered_map <ll, unordered_map <ll, ll> > hash_count;
unordered_map <ll, unordered_map <ll, pair <bool, ll> > > hash_used;

const ll p = 29;
// ll hash1[10 * maxn + 10];
// ll hash2[10 * maxn + 10];

ll pow(ll a, ll b, ll mod) {
    if (b == 0) return 1;
    ll c = pow(a, b / 2, mod);
    c = (c * c) % mod;
    return (b & 1)? (c * a) % mod : c;
}

// void make_hash(string &s, ll l, ll r) {
//     for (ll i = l; i <= r; i++) {
//         hash1[i] = ((s[i] - 'a' + 1) * pow(p, i - 1, mod7)) % mod7;
//         hash1[i] = (hash1[i] + hash1[i - 1]) % mod7;
//         hash2[i] = ((s[i] - 'a' + 1) * pow(p, i - 1, mod9)) % mod9;
//         hash2[i] = (hash2[i] + hash2[i - 1]) % mod9;
//     }
// }

// pair <ll, ll> get_hash(ll l, ll r) {
//     ll p7 = pow(p, l - 1, mod7), p9 = pow(p, l - 1, mod9);
//     ll scr1 = hash1[r] - hash1[l - 1] + mod7;
//     scr1 = (scr1 * pow(p7, mod7 - 2, mod7)) % mod7;
//     ll scr2 = hash2[r] - hash2[l - 1] + mod9;
//     scr2 = (scr2 * pow(p9, mod9 - 2, mod9)) % mod9;
//     return {scr1, scr2};
// }

unordered_map <ll, ll> p_length_7, p_length_9;

pair <ll, ll> extend_hash(pair <ll, ll> hashes, char c, ll length) {
    auto [h1, h2] = hashes;
    c -= 'a' - 1;
    if (!p_length_7[length]) p_length_7[length] = pow(p, length, mod7);
    if (!p_length_9[length]) p_length_9[length] = pow(p, length, mod9);
    h1 += (c * p_length_7[length]);
    h2 += (c * p_length_9[length]);
    return {h1 % mod7, h2 % mod9};
}

ll p_inv_7, p_inv_9;
pair <ll, ll> contract_hash(pair <ll, ll> hashes, char c) {
    auto [h1, h2] = hashes;
    c -= 'a' - 1;
    h1 += mod7 - c; h2 += mod9 - c;
    // h1 *= pow(p, mod7 - 2, mod7);
    // h2 *= pow(p, mod9 - 2, mod9);
    h1 *= p_inv_7;
    h2 *= p_inv_9;
    return {h1 % mod7, h2 % mod9};
}

void shift_hashes(pair <ll, ll>& hashes, char a, char b, ll length) {
    hashes = extend_hash(hashes, b, length);
    hashes = contract_hash(hashes, a);
}

char choose_letter(pair <ll, ll> hashes, ll k) {
    auto [h1, h2] = hashes;
    pair <ll, ll> mx = {0, 0};
    for (ll i = 0; i < 26; i++) {
        h1 += pow(p, k, mod7);
        h2 += pow(p, k, mod9);
        h1 %= mod7; h2 %= mod9;
        ll x = hash_count[h1][h2];
        mx = max(mx, {x, -i});
        debug(h1, h2, x, mx);
    }
    return 'a' - mx.second;
}



void solve() {
    p_inv_7 = pow(p, mod7 - 2, mod7);
    p_inv_9 = pow(p, mod9 - 2, mod9);
    fastio();
    ll n, k, a, b;
    scanf("%lld%lld%lld%lld", &n, &k, &a, &b);
    string s;
    cin >> s;
    if (n == k) {
        for (ll i = a; i <= b; i++) printf("a");
        printf("\n");
        exit(0);
    }
    s = '#' + s;
    pair <ll, ll> hashes = {0, 0};
    queue <char> prev_letters;
    for (ll i = 1; i <= k + 1; i++) {
        hashes = extend_hash(hashes, s[i], i - 1);
        prev_letters.push(s[i]);
        debug(hashes);
    }
    hash_count[hashes.first][hashes.second]++;
    for (ll i = k + 2; i <= n; i++) {
        shift_hashes(hashes, prev_letters.front(), s[i], k + 1);
        hash_count[hashes.first][hashes.second]++;
        prev_letters.pop();
        prev_letters.push(s[i]);
        debug(hashes);
    }
    debug(hash_count);
    vector <char> added;
    ll start;
    while (true) {
        // auto [h1, h2] = get_hash(n + added.size() - k + 1, n + added.size());
        auto [h1, h2] = contract_hash(hashes, prev_letters.front());
        if (hash_used[h1][h2].first) {
            start = hash_used[h1][h2].second;
            break;
        }
        hash_used[h1][h2] = {true, added.size()};
        char c = choose_letter({h1, h2}, k);
        debug(c, h1, h2, added.size());
        added.push_back(c);
        // make_hash(s, n + added.size(), n + added.size());
        shift_hashes(hashes, prev_letters.front(), c, k + 1);
        hash_count[hashes.first][hashes.second]++;
        prev_letters.pop();
        prev_letters.push(c);
        if (added.size() == b - n) {
            for (ll i = a - n - 1; i <= b - n - 1; i++) printf("%c", added[i]);
            printf("\n");
            exit(0);
        }
        // debug(hash1[n + added.size() - 1], hash1[n + added.size()]);
    }
    // cerr << added.size() << " " << a << " " << start << "\n";
    b -= n + 1 + start;
    a -= n + 1 + start;
    // cerr << added.size() << " " << a << " " << start << "\n";
    debug(a, b, start);
    vector <char> cycle;
    for (ll i = start; i < (ll)added.size(); i++) cycle.push_back(added[i]);
    debug(added);
    debug(cycle);
    while (a < 0 && a <= b) {
        printf("%c", added[start + a]);
        a++;
    }
    for (ll i = a; i <= b; i++) printf("%c", cycle[i % cycle.size()]);
    printf("\n");
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    ll t = 1;
    while (t--) solve();
}
