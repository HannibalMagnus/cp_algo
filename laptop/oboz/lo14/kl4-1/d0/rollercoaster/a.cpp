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
auto operator<<(ostream &o, __int128_t x) -> decltype(o) {
    return o << (long long)x;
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
#define maxn 1'000'000
#define int long long
#define intt __int128_t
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

template <int base>
class Tree {
    intt T[base << 1];
    inline int find2(int v, intt val) {
        while (v < base) {
            // if (T[2 * v + 1] <= val) v = 2 * v + 1;
            // else v = 2 * v;
            v = 2 * v;
            v += T[v + 1] <= val;
        }
        return v - base;
    }
    public:
    inline void update(int x, intt val) {
        x += base;
        T[x] = val;
        while (x > 1) {
            x >>= 1;
            T[x] = min(T[2 * x], T[2 * x + 1]);
        }
    }
    inline int find(int x, intt val) {
        x += base;
        int left = base;
        while (left <= x) {
            if (T[x] <= val) return find2(x, val);
            x = (x - 1) >> 1;
            left >>= 1;
        }
        return -1;
    }
};

int n, m;
int arr[maxn + 5];
int arr2[maxn + 5];
int sp[maxn + 5];
Tree <1 << 20> L, R;

int gauss(int x) {return x * (x + 1) / 2;}

inline int check_pillar(int x, intt l) {
    int x2 = n - x - 1;
    int ind_l = L.find(x, x * l);
    int ind_r = R.find(x2, x2 * l);
    // if (ind_l == -1 || ind_r == -1) return llinf;
    ind_r = n - ind_r - 1;
    debug(green, x, (ll)l, ind_l, ind_r);
    int res = 0;
    if (ind_l < x) res += sp[x] - ((ind_l>=0)? sp[ind_l] : 0) - gauss(x - ind_l - 1) * l;
    asrt(res > 0);
    debug(violet, res);
    if (ind_r > x) res += sp[ind_r - 1] - ((x > 0)? sp[x - 1] : 0) - gauss(ind_r - x - 1) * l;
    res -= arr2[x];
    asrt(res > 0);
    debug(violet, res);
    return res;
}

inline int solve_for_l(intt l) {
    priority_queue <pii> pq;
    for (int i = 0; i < n; i++) {
        arr2[i] = arr[i];
        sp[i] = 0;
        pq.push({-arr[i], i});
    }
    while (!pq.empty()) {
        auto [x, i] = pq.top();
        pq.pop();
        x = -x;
        if (arr2[i] < x) continue;
        if (i > 0) {
            if (arr2[i - 1] - arr2[i] > l) {
                arr2[i - 1] = arr2[i] + l;
                pq.push({-arr2[i - 1], i - 1});
            }
        }
        if (i < n - 1) {
            if (arr2[i + 1] - arr2[i] > l) {
                arr2[i + 1] = arr2[i] + l;
                pq.push({-arr2[i + 1], i + 1});
            }
        }
    }

    debug(yellow, l);
    int pre_cost = 0;
    for (int i = 0; i < n; i++) {
        pre_cost += arr[i] - arr2[i];
        L.update(i, l * i + arr2[i]);
        debug(orange, i, arr2[i], (int)(l * i + arr2[i]));
        R.update(i, l * i + arr2[n - i - 1]);
        // debug(blue, i, l * i + arr2[])
        sp[i] = arr2[i] + ((i > 0)? sp[i - 1] : 0);
    }
    debug(yellow, pre_cost);
    for (int i = 0; i < n; i++) {
        if (check_pillar(i, l) + pre_cost <= m) return i;
    }
    return -1;
}

void solve() {
    cin >> n >> m;
    int l = 0, r = 0;
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
        r = max(r, arr[i]);
    }
    while (l < r) {
        int mid = (l + r) / 2;
        if (solve_for_l(mid) == -1) l = mid + 1;
        else r = mid;
    }
    int k = solve_for_l(l) + 1;
    cout << k << " " << l << "\n";
}

signed main() {
    asrt(maxn + 0 != 0);
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    fastio();
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
