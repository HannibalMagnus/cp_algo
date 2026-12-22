#include <iostream>
#include <set>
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
#define maxn 3'000
typedef long long ll;
typedef long double ld;

unordered_map <int, bool> exists;

int parent[maxn + 5];
vector <int> children[maxn + 5];
int length[maxn + 5];
int abs_length[maxn + 5];

// int fparent[maxn + 5];
// int fsize[maxn + 5];

inline vector <int> make_divisors(int x) {
    vector <int> divisors;
    for (int i = 1; i * i <= x; i++) 
     if (x % i == 0) {
        divisors.push_back(i);
        if (i != (x / i))
         divisors.push_back(x / i);
    }
    return divisors;
}

inline void solve() {
    int n, m, k, s;
    cin >> n >> m >> k >> s;
    s++;
    exists[0] = true;;
    for (int i = 1; i <= n; i++) {
        static int p, l;
        cin >> p >> l;
        l++;
        parent[i] = p;
        children[p].push_back(l);
        length[i] = l;
        abs_length[i] = abs_length[p] + l;
        exists[abs_length[i]] = true;
        debug(i, abs_length[i]);
    }
    for (int j = 1; j <= m; j++) {
        static int p, l;
        cin >> p >> l;
        l++;
        if (abs_length[p] + l == k) {
            cout << "YES\n";
            continue;
        }
        int v = p;
        bool found = false;
        vector <int> path;
        while (v >= 0) {
            path.push_back(v);
            int diff = k - (abs_length[p] - abs_length[v]) - l;
            debug(p, v, abs_length[p], abs_length[v], abs_length[p] - abs_length[v]);
            debug(k, l, diff);
            if (exists[diff - s]) {
                found = true;
                break;
            }
            if (v == 0) break;
            v = parent[v];
        }
        if (found) {
            cout << "YES\n";
            continue;
        }
        int diff = k - abs_length[p] - l;
        auto divisors = make_divisors(diff);
        unordered_map <int, bool> on_path;
        path = {path.rbegin(), path.rend()};
        for (auto i: path) {
            on_path[abs_length[i]] = true;
            for (auto d: divisors) 
             if (on_path[abs_length[i] - d + s] == true) {
                found = true;
                break;
            }
            if (found) break;
        }
        if (found) cout << "YES\n";
        else cout << "NO\n";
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
