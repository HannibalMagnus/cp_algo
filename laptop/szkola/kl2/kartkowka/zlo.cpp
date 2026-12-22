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
#define maxn 4'000'000
typedef long long ll;
typedef long double ld;

struct Node {
    unsigned char mx, left, right;
    bool full;
    Node(int set_mx = 0, int set_left = 0, int set_right = 0, bool set_full = 0) {
        mx = set_mx;
        left = set_left;
        right = set_right;
        full = set_full;
    }
    Node operator+(const Node& x) {
        int mx2 = max({(int)mx, (int)x.mx, (int)right + x.left});
        int left2 = left;
        int right2 = x.right;
        if (full) left2 = mx + x.left;
        if (x.full) right2 = right + x.mx;
        bool full2 = full && x.full;
        return Node(mx2, left2, right2, full2);
    }
};
void operator+=(Node a, Node b) {
    a = a + b;
}
ostream& operator<<(ostream& o, const Node& n) {
    return o << '(' << n.mx << ", " << n.left << ", " << n.right << ", " << n.full << ')';
}

const int base = 1 << 22;
class Tree {
    Node T[base << 1];
    public:
    void update(int x, int val) {
        x += base;
        T[x] = Node(val, val, val, val);
        while (x > 0) {
            x >>= 1;
            T[x] = T[2 * x] + T[2 * x + 1];
        }
    }
    void set(int x, int val) {
        x += base;
        T[x] = Node(val, val, val, val);
    }
    void full_update() {
        for (int i = base - 1; i > 0; i--) {
            T[i] = T[2 * i] + T[2 * i + 1];
        }
    }
    int query(int a, int b) {
        vector <Node> left, right;
        a += base;
        b += base;
        while (a <= b) {
            if (a % 2 == 1) left.push_back(T[a]);
            if (b % 2 == 0) right.push_back(T[b]);
            a = (a + 1) / 2;
            b = (b - 1) / 2;
        }
        reverse(all(right));
        Node scr;
        debug(left);
        debug(right);
        for (Node i: left) {
            scr = scr + i;
            debug(scr, i);
        }
        for (Node i: right) {
            scr = scr + i;
            debug(scr, i);
        }
        debug(scr);
        return scr.mx;
    }
};

bool primes[maxn + 5];
void generate() {
    // primes[0] = true;
    // primes[1] = true;
    for (int i = 2; i <= maxn; i++) {
        if (!primes[i])
         for (int j = 2 * i; j <= maxn; j += i)
         primes[j] = true;
    }
}

Tree T;

void solve() {
    generate();
    for (int i = 0; i <= maxn; i++) T.set(i, primes[i]);
    T.full_update();
    int q;
    scanf("%d", &q);
    while (q--) {
        int a, b;
        scanf("%d%d", &a, &b);
        printf("%d\n", T.query(a, b));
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
