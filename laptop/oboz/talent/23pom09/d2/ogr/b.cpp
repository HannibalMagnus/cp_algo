#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>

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
#define check(x) if (!(x)) { cerr << "Check failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#define check(x)
#endif
#define pii pair<int,int>
#define inf 2'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define all(x) x.begin(),x.end()
#define maxn 1'000
typedef long long ll;

const int base = 1 << 13;
class Tree {
    int T[base << 1];
    public:
    void update(int x, int val = 0) {
        x += base;
        T[x] = val;
        while(x > 0) {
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
    void clear(int n) {
        for (int i = 0; i <= n; i++) update(i);
    }
};

int trees[maxn + 5];
Tree dp;

int solve(int n) {
    dp.clear(n);
    vector <pair<int, int>> tree_order;
    for (int i = 1; i <= n; i++)
     if (trees[i] > 0) 
     tree_order.push_back({trees[i], i});
    sort(all(tree_order));
    for (auto i: tree_order) {
        int index = i.second;
        dp.update(index, 1 + dp.query(1, index - 1));
    }
    return dp.query(1, n);
}

signed main() {
    fastio();
    int n, m;
    scanf("%d%d", &n, &m);
    int size_increase = m + 2;
    while (m--) {
        int type;
        scanf("%d", &type);
        if (type == 1) {
            int p, w;
            scanf("%d%d", &p, &w);
            trees[p] = w + size_increase;
        } else {
            int x;
            scanf("%d", &x);
            int i = 0;
            while(x > 0) {
                i++;
                if (trees[i] > 0) x--;
            }
            trees[i] = 0;
        }
        size_increase--;
        printf("%d\n", solve(n));
    }
}
