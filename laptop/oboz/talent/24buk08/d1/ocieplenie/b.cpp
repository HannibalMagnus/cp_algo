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
#define maxn 300'000
typedef long long ll;
typedef long double ld;

int n, d;

int arr[maxn + 5];

bool is_possible(int mask) {
    int cnt = 0;
    while (mask > 0) {
        if (mask & 1) {
            if (cnt > d) return false;
            cnt = 0;
        }
        cnt++;
        mask >>= 1;
    }
    return true;
}

int score(int mask) {
    vector <int> v;
    for (int i = 0; i < n; i++)
     if (mask & (1 << i)) v.push_back(arr[n - i - 1]);
    v = {rev(v)};
    debug(v);
    int mx = 0;
    int scr = 0;
    for (int i: v)
     if (i > mx) {
        mx = i;
        scr++;
    }
    return scr;
}

void slow_solve() {
    for (int i = 0; i < n; i++) cin >> arr[i];
    int mx = 0;
    for (int i = 1; i < (1 << n); i += 2) 
     if (is_possible(i)) {
        int scr = score(i);
        debug(i, scr);
        mx = max(mx, scr);
    }
    cout << mx << "\n";
}

void d1_solve() {
    priority_queue <decrease(pii)> pq;
    int scr = 0;
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        int mx = 0;
        while (!pq.empty())
         if (pq.top().first < x) {
            mx = max(mx, pq.top().second);
            pq.pop();
        } else break;
        mx++;
        scr = max(mx, scr);
        pq.push({x, mx});
    }
    cout << scr << "\n";    
}

void solve() {
    cin >> n >> d;
    if (d == 1) d1_solve();
    else slow_solve();
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
