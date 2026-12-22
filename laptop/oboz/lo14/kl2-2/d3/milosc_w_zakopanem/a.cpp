#include <iostream>
#include <algorithm>
#include <vector>
#include <random>
#include <chrono>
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
#define asrt(x) if (!(x)) { cerr << "Assertion failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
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
#define maxn 500
typedef long long ll;
typedef long double ld;

// #define LOCAL
#ifdef LOCAL

int love[maxn + 5];
int type[maxn + 5];

void start(int n) {
    int dummy;
    for (int i = 1; i <= n; i++) cin >> dummy;
    for (int i = 1; i <= n; i++) cin >> type[i];
    for (int i = 1; i <= n; i++) cin >> love[i];
}

int query(vector <int> &v) {
    if (v.size() == 1) return 1;
    vector <int> types;
    for (int i: v) {
        int t = type[i];
        for (int j = 0; j < (int)v.size(); j++)
         if (v[j] == love[i])
         t = type[v[j]];
        types.push_back(t);
    }
    int same = 0;
    sort(all(types));
    for (int i = 1; i < (int)types.size(); i++)
     same += types[i] == types[i - 1];
    // debug('q', v, types.size() - same);
    return types.size() - same;
}

#else
void start(...) {}
int query(vector <int> &v) {
    if (v.size() == 1) return 1;
    cout << "? " << v.size();
    for (auto i: v) cout << " " << i;
    cout << "\n" << flush;
    int res;
    cin >> res;
    return res;
}
#endif

vector <int> _left, _right;
int side[maxn + 5];

vector <int> g[maxn + 5];

bool visited[maxn + 5];
vector <int> clear_vis;
void change_side(int v) {
    visited[v] = true;
    clear_vis.push_back(v);
    side[v] = -side[v];
    for (auto i: g[v]) 
     if (!visited[i])
     change_side(i);
}

void rewrite() {
    int lback = _left.size() - 1, rback = _right.size() - 1;
    debug(_left, _right);
    while (lback >= 0) {
        if (side[_left[lback]] == 1) lback--;
        else break;
    }
    while (rback >= 0) {
        if (side[_right[rback]] == -1) rback--;
        else break;
    }
    for (int i = 0; i <= lback; i++)
     if (side[_left[i]] == 1) {
        swap(_left[i], _left[lback]);
        lback--;
    }
    for (int i = 0; i <= rback; i++)
     if (side[_right[i]] == -1) {
        swap(_right[i], _right[rback]);
        rback--;
    }
    vector <int> swp;
    for (int i = _left.size() - 1; i > lback; i--) {
        swp.push_back(_left[i]);
        _left.pop_back();
    }
    for (int i = _right.size() - 1; i > rback; i--) {
        _left.push_back(_right[i]);
        _right.pop_back();
    }
    for (auto i: swp) _right.push_back(i);
    debug(_left, _right);
}

vector <int> find(vector <int> &v, int l, int r, int x) {
    vector <int> v2 = {x};
    for (int i = l; i <= r; i++) v2.push_back(v[i]);
    if (query(v2) < (int)v2.size()) {
        if (l == r) return {v[l]};
        int mid = (l + r) / 2;
        auto va = find(v, l, mid, x);
        auto vb = find(v, mid + 1, r, x);
        for (auto i: vb) va.push_back(i);
        return va;
    } else return {};
}

void add(int x) {
    vector <int> v1 = find(_left, 0, _left.size() - 1, x);
    vector <int> v2 = find(_right, 0, _right.size() - 1, x);
    debug(x, v1, v2);
    if (!v1.empty() && !v2.empty()) {
        for (int i: clear_vis) visited[i] = false;
        clear_vis.clear();
        for (int i: v1) change_side(i);
        _left.push_back(x);
        side[x] = -1;
        rewrite();
    } else if (v1.empty()) {
        side[x] = -1;
        _left.push_back(x);
    } else {
        side[x] = 1;
        _right.push_back(x);
    }
    for (int i: v1) {
        g[i].push_back(x);
        g[x].push_back(i);
    }
    for (int i: v2) {
        g[i].push_back(x);
        g[x].push_back(i);
    }
    debug(side[x], g[x]);
}

void solve() {
    srand(chrono::high_resolution_clock::now().time_since_epoch().count());
    int n;
    cin >> n;
    start(2 * n);
    vector <int> tmp;
    for (int i = 1; i <= 2 * n; i++) tmp.push_back(i);
    random_shuffle(all(tmp));
    for (int i: tmp) add(i);
    for (int i = 1; i <= 2 * n; i++) debug(i, g[i], side[i]);
    // if ((int)_left.size() != n) cout << "! -1 -1\n" << flush;
    for (int i: _left) {
        int scr = g[i][0];
        if (g[i].size() > 1) {
            for (int x: g[i]) {
                vector <int> v;
                for (int j = 1; j <= 2 * n; j++)
                 if (j != x && j != i)
                 v.push_back(j);
                if (query(v) <= n - 1) {
                    debug(i, x, v);
                    scr = x;
                    break;
                }
            }
        }
        cout << "! " << i << " " << scr << "\n";
    }
    cout << flush;
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
