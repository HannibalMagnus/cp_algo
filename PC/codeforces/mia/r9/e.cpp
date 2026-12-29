#include <bits/stdc++.h>
#include <queue>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/trie_policy.hpp>
//using namespace __gnu_pbds

using namespace std;

template<class A, class B, class C>
ostream& operator<<(ostream& o, const tuple<A, B, C>& t) {
    return o << '(' << get<0>(t) << ", " << get<1>(t) << ", " << get<2>(t) << ')';
}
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
auto operator<<(ostream& o, const string& s) -> decltype(o) {
    for (const auto& e : s) {
        o << e;
    }
    return o;
}
#define red "\x1b[38;2;255;75;75m"
#define blue "\x1b[38;2;75;75;255m"
#define green "\x1b[38;2;75;255;75m"
#define gray "\x1b[38;2;140;140;140m"
#define cyan "\x1b[38;2;75;255;255m"
#define yellow "\x1b[38;2;255;255;75m"
#define violet "\x1b[38;2;190;100;255m"
#define orange "\x1b[38;2;255;180;50m"
#define reset "\x1b[0m"
#define bold "\x1b[1m"
#define underline "\x1b[4m"
#define italic "\x1b[3m"
#define strikethrough "\x1b[9m"
#define invert "\x1b[7m"
//#define DEBUG
#ifdef DEBUG
#define fastio()
#define deb(x...) cerr << "[" #x "]: ", [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << reset << "\n"
#define debug(c, x...) cerr << "[" #x "]: " << c, [](auto... $) {((cerr << $ << "; "), ...); }(x), cerr << reset << "\n"
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define deb(...)
#define debug(...)
#endif
#ifdef LOCAL
#define asrt(x) if (!(x)) { cerr << red << bold << "Assertion failed: " << reset << italic << #x << reset << " in line " << __LINE__ << endl; exit(1); }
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
#define maxn 100
#define int long long
typedef long long ll;
typedef long double ld;
int popcount(int x) {
    int scr = 0;
    while (x > 0) {
        scr += x & 1;
        x >>= 1;
    }
    return scr;
}

int area(pii a, pii b, pii c) {
    auto [xa, ya] = a;
    auto [xb, yb] = b;
    auto [xc, yc] = c;
    return abs((xa - xc) * (yb - yc) - (xb - xc) * (ya - yc));
}

pii vertices[maxn + 5];

set <int> v_left;
bool not_eaten[maxn + 5];
priority_queue <pair <int, tuple <int, int, int>>> pq;

bool check(tuple <int, int, int> t) {
    auto [a, b, c] = t;
    return not_eaten[a] && not_eaten[b] && not_eaten[c];
}

pii get_neighbors(int v) {
    int l, r;
    auto it = v_left.lower_bound(v);
    if (it == v_left.begin()) l = *v_left.rbegin();
    else {
        it--;
        l = *it;
        it++;
        debug(red, v, l);
    }
    it++;
    if (it == v_left.end()) r = *v_left.begin();
    else r = *it;

    return {l, r};
}

void add(int v) {
    auto [l, r] = get_neighbors(v);
    int a = area(vertices[l], vertices[v], vertices[r]);
    debug(yellow, v);
    debug(blue, l, r, a);
    pq.push({-a, {l, v, r}});
}

void cut(int v) {
    auto [l, r] = get_neighbors(v);
    v_left.erase(v);
    debug(cyan, v_left);
    not_eaten[v] = false;
    add(l);
    add(r);
}

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        static int x, y;
        cin >> x >> y;
        vertices[i] = {x, y};
        not_eaten[i] = true;
        v_left.insert(i);
    }
    debug(cyan, v_left);
    for (int i = 1; i <= n; i++) add(i);
    if (n & 1) cout << "Beatrice" << endl;
    else cout << "Alberto" << endl;
    n -= 2;
    while (n--) {
        if (n & 1) {
            while (!check(pq.top().second)) pq.pop();
            auto t = pq.top();
            debug(green, t);
            int x = get<1>(t.second);
            pq.pop();
            cout << x << endl;
            cut(x);
        } else {
            static int x;
            cin >> x;
            cut(x);
        }
    }
}

signed main() {
    asrt(maxn + 0 != 0);
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
