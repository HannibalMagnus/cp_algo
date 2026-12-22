#include <chrono>
#include <iostream>
#include <random>
#include <queue>
#include <unordered_map>
#include <iomanip>
#include <algorithm>
#include <vector>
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
#define ntmod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define rev(x) x.rbegin(),x.rend()
#define decrease(x) x,vector<x>,greater<x>
#define bits(x) ((x==0)?0:32-__builtin_clz(x))
#define arrsize(x) (sizeof(x)/sizeof(x[0]))
#define maxn 1'000
#define int long long
typedef long long ll;
typedef long double ld;
inline int popcount(int x) {
    static int scr;
    scr = 0;
    while (x > 0) {
        scr += x & 1;
        x >>= 1;
    }
    return scr;
}

vector <int> ord;

// #define DEBUG
// #undef DEBUG
#ifdef LOCAL
int g, bd;
int q_cnt = 0;
vector <pair <vector <int>, bool> > q_mem;
bool query(vector <int> q, bool remember = false) {
    if (remember) q_mem.push_back({q, 0});
    q_cnt++;
    bool has_g = 0;
    for (int i: q) {
        if (ord[i] == bd) return false;
        if (ord[i] == g) has_g = 1;
    }
    if (has_g && remember) q_mem.back().second = 1;
    return has_g;
}
#else
int q_cnt = 0;
vector <pair <vector <int>, bool> > q_mem;
bool query(vector <int> q, bool remember = false) {
    q_cnt++;
    // if (q_cnt > 29) return rand() % 2;
    assert(q_cnt <= 29);
    cout << "? " << q.size();
    for (int i: q)
     cout << " " << ord[i];
    cout << endl;
    q.clear();
    string response;
    cin >> response;
    bool res = response == "YES";
    if (remember) q_mem.push_back({q, res});
    return res;
}
#endif

int find_good(vector <int> v, bool init = true) {
    // debug(violet, v, init);
    if (init && v.size() == 1) return v[0];
    if (!init) {
        if (!query(v)) return -1;
        if (v.size() == 1) return v[0];
    }
    vector <int> v1;
    int mid = (v.size() + 1) / 2;
    for (int i = 0; i < mid; i++) v1.push_back(v[i]);
    int x = find_good(v1, 0);
    if (x != -1) return x;
    v1.clear();
    for (int i = mid; i < (int)v.size(); i++) v1.push_back(v[i]);
    return find_good(v1, 1);
}

bool in_set[maxn + 5];

void split_interval(vector <pii> &v) {
    vector <pii> res;
    for (auto [l, r]: v) {
        int mid = (l + r) / 2;
        if ((l - r) % 2 == 0) mid -= rand() % 2;
        res.push_back({l, mid});
        res.push_back({mid + 1, r});
    }
    v = res;
}

int find_bad(vector <int> v, int good, bool init = true) {
    // debug(cyan, v, good, init);
    if (init && v.size() == 1) return v[0];
    if (!init) {
        v.push_back(good);
        if (query(v)) return -1;
        v.pop_back();
        if (v.size() == 1) return v[0];
    }
    vector <int> v1;
    int mid = (v.size() + 1) / 2;
    for (int i = 0; i < mid; i++) v1.push_back(v[i]);
    int x = find_bad(v1, good, 0);
    if (x != -1) return x;
    v1.clear();
    for (int i = mid; i < (int)v.size(); i++) v1.push_back(v[i]);
    return find_bad(v1, good, 1);
}

int possible[maxn + 5];

int find_bad2(vector <int> v, int good) {
    debug(orange, v, good);
    for (auto i: v) possible[i] = 1;
    for (auto [q, b]: q_mem) {
        if (b) {
            for (auto i: q) possible[i] = 0;
        } else {
            bool has_good = 0;
            for (int i: q)
             if (i == good)
             has_good = 1;
            if (!has_good) for (int i: q) possible[i] = 0;
        }
    }
    vector <int> v_res;
    for (int i: v) {
        if (possible[i]) v_res.push_back(i);
        // debug(red, i, possible[i], ord[i]);
    }
    debug(yellow, v_res.size());
    return find_bad(v_res, good);
}

bool possible_bad;

inline void solve() {
    srand(chrono::high_resolution_clock::now().time_since_epoch().count());
    int n;
    cin >> n;
    for (int i = 0; i <= n; i++) ord.push_back(i);
    for (int i = 2; i <= n; i++) swap(ord[i], ord[rand() % i + 1]);
    // for (int i = 1; i <= n; i++) debug(cyan, i, ord[i]);
    #ifdef LOCAL
    cin >> g >> bd;
    #endif
    // int bundle_size = (n + 1) / 2;
    vector <pii> intervals = {{1, n / 2}, {n / 2 + 1, n}};
    vector <int> good_set;
    vector <int> bad_set;
    int mx;
    while (true) {
        vector <int> set1, set2;
        for (int i = 1; i <= n; i++) in_set[i] = 0;
        for (int i = 0; i < (int)intervals.size(); i++) 
         for (int j = intervals[i].first; j <= intervals[i].second; j++) {
            if (i & 1) set2.push_back(j);
            else set1.push_back(j);
            assert(!in_set[j]);
            in_set[j] = 1;
        }
        for (int i = 1; i <= n; i++) assert(in_set[i]);
        // debug(cyan, set1);
        // debug(yellow, set2);
        bool b1 = query(set1, 1);
        // debug(green, b1);
        if (b1) {
            good_set = set1;
            bad_set = set2;
            break;
        }
        bool b2 = query(set2, 1);
        // debug(violet, b2);
        if (b2) {
            q_mem.pop_back();
            q_mem.pop_back();
            good_set = set2;
            bad_set = set1;
            break;
        }
        mx = 0;
        for (auto [a, b]: intervals) mx = max(mx, b - a + 1);
        if (mx == 1) assert(0);
        split_interval(intervals);
    }
    debug(violet, good_set.size(), bad_set.size(), q_cnt, mx);
    int good = find_good(good_set);
    for (auto [q, b]: q_mem) debug(green, q, b);
    int bad = find_bad2(bad_set, good);
    #ifdef LOCAL
    cout << "queries: " << q_cnt << "\n";
    #endif
    cout << "! " << ord[good] << " " << ord[bad] << endl;
}

signed main() {
    // asrt(maxn + 0 != 0);
    // if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
