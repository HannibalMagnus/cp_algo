#include <bits/stdc++.h>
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
#define violet "\x1b[38;2;155;30;255m"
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
#define maxn 300'000
#define int long long
typedef long double ld;
int popcount(int x) {
    int scr = 0;
    while (x > 0) {
        scr += x & 1;
        x >>= 1;
    }
    return scr;
}

template <int base>
class Tree {
    int T[base << 1];
    int dance(int sum, int v, int l, int r) {
        if (v >= base) return v - base;
        if (T[2 * v] < sum) return dance(sum - T[2 * v], 2 * v + 1, (l + r) / 2 + 1, r);
        else return dance(sum, 2 * v, l, (l + r) / 2);
    }
    public:
    inline void update(int x, int val) {
        x += base;
        T[x] = val;
        while (x >>= 1) {
            T[x] = T[x << 1] + T[x << 1 | 1];
        }
    }
    inline int query(int l, int r) {
        l += base;
        r += base;
        int res = 0;
        while (l <= r) {
            if (l & 1) res += T[l++];
            if (!(r & 1)) res += T[r];
            l = (l + 1) >> 1;
            r = (r - 1) >> 1;
        }
        return res;
    }
    int find_sum(int sum, int start) {
        return dance(sum + query(0, start - 1), 1, 0, base - 1);
    }
};

Tree <1 << 21> sum, active;

vector <tuple <int, int, int> > queries;

vector <pii> acorns;

void process_queries(int q) {
    for (int i = 1; i <= q; i++) {
        static int t, a, b;
        cin >> t >> a;
        if (t == 1) cin >> b;
        else b = 0;
        queries.push_back({t, a, b});
        if (t == 2) acorns.push_back({a, 0});
    }
}

void put_acorns_on_a_tree() {
    acorns.push_back({0, 0});
    acorns.push_back({llinf, 1});
    acorns.push_back({llinf, 1});
    sort(all(acorns));
    debug(green, acorns);
    for (int i = 0; i < (int)acorns.size(); i++) {
        auto [a, b] = acorns[i];
        sum.update(i, a * b);
        active.update(i, b);
    }
}

int find_first_too_big(int current_size) {
    // debug(green, current_size);
    int l = 0, r = acorns.size() - 1;
    while (l < r) {
        int mid = (l + r) >> 1;
        if (acorns[mid].first < current_size) l = mid + 1;
        else r = mid;
    }
    int res = active.find_sum(1, l);
    // debug(green, res);
    return res;
}

int query(int start, int end) {
    debug(red, start, end);
    vector <pii> intervals = {{0, find_first_too_big(start) - 1}};
    int scr = 0;
    while (start < end) {
        int too_big_ind = find_first_too_big(start);
        int goal = min(acorns[too_big_ind].first + 1, end);
        debug(blue, goal);
        while (!intervals.empty()) {
            auto [a, b] = intervals.back();
            int sum_on_interval = sum.query(a, b);
            debug(cyan, scr, start, sum_on_interval, a, b);
            if (start + sum_on_interval <= goal) {
                start += sum_on_interval;
                scr += active.query(a, b);
                intervals.pop_back();
                if (start == goal) break;
                continue;
            }
            int whats_left = sum_on_interval - (goal - start);
            int whats_left_index = sum.find_sum(whats_left + 1, a) - 1;
            debug(violet, whats_left, whats_left_index);
            intervals.back().second = whats_left_index;
            scr += active.query(whats_left_index + 1, b);
            start += sum.query(whats_left_index + 1, b);
            debug(yellow, start, scr);
            break;
        }
        if (start >= goal) {
            int next_too_big = find_first_too_big(start);
            debug(green, too_big_ind, next_too_big, acorns[next_too_big]);
            intervals.push_back({too_big_ind, next_too_big - 1});
        }
        if (intervals.empty()) break;
    }
    if (start < end) return -1;
    return scr;
}

void activate(int x) {
    int l = 0, r = acorns.size() - 1;
    while (l < r) {
        int mid = (l + r + 1) / 2;
        if (acorns[mid] > pii(x, 0)) r = mid - 1;
        else l = mid;
    }
    debug(red, "activate", l, x, acorns[l]);
    acorns[l].second = 1;
    active.update(l, 1);
    sum.update(l, x);
    debug(green, acorns);
}

void deactivate(int x) {
    int l = 0, r = acorns.size() - 1;
    while (l < r) {
        int mid = (l + r) / 2;
        if (acorns[mid] > pii(x, 0)) r = mid;
        else l = mid + 1;
    }
    debug(red, "deactivate", l, x, acorns[l]);
    acorns[l].second = 0;
    active.update(l, 0);
    sum.update(l, 0);
    debug(green, acorns);
}

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        static int a;
        cin >> a;
        acorns.push_back({a, 1});
    }
    int q;
    cin >> q;
    process_queries(q);
    put_acorns_on_a_tree();
    for (auto [t, a, b]: queries) {
        if (t == 1) cout << query(a, b) << "\n";
        else if (t == 2) activate(a);
        else deactivate(a);
    }
}

signed main() {
    if (maxn + 0 == 0) {
        cerr << ".=============================.\n| WARNING - maxn is undefined |\n'============================='\n";
        cin.get();
    }
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
