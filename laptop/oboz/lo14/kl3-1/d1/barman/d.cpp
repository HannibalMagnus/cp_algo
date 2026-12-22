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
#else
#define fastio() ios_base::sync_with_stdio(0); cin.tie(0);
#define debug(...)
#endif
#ifdef LOCAL
#define asrt(x) if (!(x)) { cerr << "Assertion failed: " << #x << " in line " << __LINE__ << endl; exit(1); }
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
typedef long long ll;
typedef long double ld;

template <int base>
class Tree {
    int T[base << 1];
    int find(int sum, int v = 1, int l = 0, int r = base - 1) {
        // debug(sum, v, l, r, T[v]);
        if (v >= base) return l;
        if (T[2 * v] >= sum) return find(sum, 2 * v, l, (l + r) / 2);
        return find(sum - T[2 * v], 2 * v + 1, (l + r) / 2 + 1, r);
    }
    public:
    void clear() { for (int i = 0; i < (base << 1); i++) T[i] = 0; }
    void update(int x, int val) {
        x += base;
        T[x] = val;
        while (x >>= 1) T[x] = T[x << 1] + T[x << 1 | 1];
    }
    int query(int l, int r) {
        l += base;
        r += base;
        int scr = 0;
        while (l <= r) {
            if (l & 1) scr += T[l];
            if (!(r & 1)) scr += T[r];
            l = (l + 1) >> 1;
            r = (r - 1) >> 1;
        }
        return scr;
    }
    // int nth_element(int start, int n) {
    //     return find(n + query(0, start - 1));
    // }
    int nth_element(int n) {
        return find(n);
    }
};

vector <int> arr;

Tree <1 << 20> is_bigger;

int where_is(int i, int count) {
    int pre = is_bigger.query(0, i - 1);
    debug(pre);
    if (pre >= count) return i - count;
    int res = is_bigger.nth_element(count) - count;
    debug(res);
    return res;
}

void solve_for_f(int count, vector <int> &v) {
    is_bigger.clear();
    vector <pii> elems;
    for (int i = 0; i < (int)v.size(); i++) elems.push_back({v[i], i});
    sort(all(elems), greater<pii>());
    vector <int> res(v.size());
    debug(elems);
    for (int i = 0; i < (int)elems.size(); i++) {
        auto [x, ind] = elems[i];
        debug(x, ind);
        int ind2;
        if (count > i) ind2 = res.size() - i - 1;
        else ind2 = where_is(ind, count);
        res[ind2] = x;
        // debug(ind2);
        is_bigger.update(ind, 1);
    }
    debug(res);
    v = res;
}

void solve_for_b(int count) {
    vector <int> arr2 = (arr);
    arr2 = {rev(arr2)};
    for (int &i: arr2) i *= -1;
    solve_for_f(count, arr2);
    for (int &i: arr2) i *= -1;
    arr2 = {rev(arr2)};
    arr = arr2;
}

void solve() {
    int n, k;
    cin >> n >> k;
    arr.resize(n);
    for (int i = 0; i < n; i++) cin >> arr[i];
    string s;
    cin >> s;
    sort(all(s));
    int streak = 0;
    char prev = s[0];
    for (char c: s) {
        if (c == prev) streak++;
        else {
            if (prev == 'F') solve_for_f(streak, arr);
            else solve_for_b(streak);
            streak = 1;
            prev = c;
        }
    }
    if (prev == 'F') solve_for_f(streak, arr);
    else solve_for_b(streak);
    for (int i: arr) cout << i << " ";
    cout << "\n";
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
