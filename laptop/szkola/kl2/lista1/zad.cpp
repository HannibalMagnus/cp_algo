#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <unordered_map>
#include <assert.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/trie_policy.hpp>
//using namespace __gnu_pbds
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/trie_policy.hpp>
using namespace __gnu_pbds;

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
#define maxn 200'000
typedef long long ll;
typedef long double ld;

const int base = 1 << 20;
class Tree {
    int T[base << 1];
    public:
    void update(int x, int val) {
        x += base;
        T[x] = val;
        while (x > 0) {
            x >>= 1;
            T[x] = max(T[2 * x], T[2 * x + 1]);
        }
    }
    int query(int a, int b) {
        a += base;
        b += base;
        int scr = 0;
        while (a <= b) {
            scr = max({scr, T[a], T[b]});
            a = (a + 1) >> 1;
            b = (b - 1) >> 1;
        }
        return scr;
    }
};

int n;
Tree cost;

int unifind[2 * maxn + 5];
vector <int> connected[maxn + 5];

int find(int x) {
    // return (unifind[x] == x)? x : unifind[x] = find(unifind[x]);
    return unifind[x];
}
void uni(int a, int b, int c) {
    a = find(a); b = find(b);
    if (connected[a].size() < connected[b].size()) swap(a, b);
    for (int i: connected[b]) {
        if (find((i > n)? i - n : i + n) == a) cost.update((i > n)? i - n : i, c);
        else connected[a].push_back(i), unifind[i] = a;
    }
}

void solve() {
    int m, q;
    scanf("%d%d%d", &n, &m, &q);
    for (int i = 0; i <= 2 * n + 1; i++) {
        unifind[i] = i;
        connected[i] = vector<int>(1, i);
        if (i > n) uni(i, i - n, 0);
    }
    for (int i = 1; i <= m; i++) {
        int a, b;
        scanf("%d%d", &a, &b);
        if (find(a) != find(b)) {
            uni(a, b, i);
        }
    }
    while (q--) {
        int a, b;
        scanf("%d%d", &a, &b);
        printf("%d\n", cost.query(a, b - 1));
    }
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    // cerr << "WARNING - maxn is too low";
    int t = 1;
    while (t--) solve();
}
