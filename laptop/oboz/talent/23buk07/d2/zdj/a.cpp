#include <bits/stdc++.h>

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
typedef long long ll;
#define ppi pair<pair <int, int>,pair<int,int> >
#define fi first
#define sc second

const int base = 1 << 18;
class Tree {
    int T[base << 1];
    int lz[base << 1];
    int a, b, c;

    void lazy(int v) {
        T[v] += lz[v];
        if (v < base)
         lz[2 * v] = lz[2 * v + 1] = lz[v];
        lz[v] = 0;
    }

    int upd(int l = 0, int r = base - 1, int v = 1) {
        lazy(v);
        if (a <= l && r <= b) {
            lz[v] = c;
            lazy(v);
            return T[v];
        }
        if (r <= a || b <= l) return T[v];
        return T[v] = max(upd(l, (l + r) / 2, 2 * v), upd((l + r)/ 2 + 1, r, 2 * v + 1));
    }

    int que(int l = 0, int r = base - 1, int v = 1) {
        lazy(v);
        if (a <= l && r <= b) return T[v];
        if (r <= a || b <= l) return 0;
        return max(que(l, (l + r) / 2, 2 * v), que((l + r) / 2 + 1, r, 2 * v + 1));
    }

    public:
    void update(int left, int right, int value) {
        a = left; b = right; c = value;
        upd();
    }
    int query() {
        return T[1];
    }
};

Tree T;

vector <ppi> events;

signed main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        int a, b, c, d;
        scanf("%d%d%d%d", &a, &b, &c, &d);
        events.push_back({{a, -1}, {b, d}});
        events.push_back({{c, 1}, {b, d}});
    }
    for (int i = 0; i < 2 * n; i++) {
        // events[i].sc.fi -= mn - 1;
        // events[i].sc.sc -= mn - 1;
    }
    debug(events);
    sort(events.begin(), events.end());
    int mx = 0;
    for (auto i: events) {
        T.update(i.sc.fi, i.sc.sc, -i.fi.sc);
        mx = max(mx, T.query());
        debug(mx, i);
    }
    printf("%d\n", mx);
}