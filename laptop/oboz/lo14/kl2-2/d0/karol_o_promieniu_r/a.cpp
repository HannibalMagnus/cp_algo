#include <iostream>
#include <cmath>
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
#define inf 2'000'000'000
#define llinf 8'000'000'000'000'000'000
#define mod 998'244'353
#define mod7 1'000'000'007
#define mod9 1'000'000'009
#define eps 0.00000000001
#define all(x) x.begin(),x.end()
#define rev(x) x.rbegin(),x.rend()
#define decrease(x) x,vector<x>,greater<x>
#define maxn 500'000
typedef long long ll;
typedef long double ld;

pair <ld, ld> delta_solver(ld a, ld b, ld c) {
    ld delta = b * b - 4 * a * c;
    debug(delta);
    if (delta < 0) return {-1, -1};
    delta = sqrt(delta);
    return {(-b - delta) / (2 * a), (-b + delta) / (2 * a)};
}

vector <pair <ld, int> > events;

bool comp(pair <ld, int> &a, pair <ld, int> &b) {
    auto [a1, a2] = a;
    auto [b1, b2] = b;
    if (a1 < b1) return true;
    if (a1 > b1) return false;
    if (a2 < b2) return false;
    return true;
}

void solve() {
    int n;
    ld r;
    cin >> n >> r;
    ld xk, yk, vxk, vyk;
    cin >> xk >> yk >> vxk >> vyk;
    for (int i = 1; i <= n; i++) {
        ld x, y, vx, vy;
        cin >> x >> y >> vx >> vy;
        x -= xk; y -= yk; vx -= vxk; vy -= vyk;
        if (vx == 0 && vy == 0) {
            if (x * x + y * y < r * r + eps) events.push_back({-1, 1});
            continue;
        }
        auto [z1, z2] = delta_solver(vx*vx+vy*vy, 2*(vx*x+vy*y), y*y+x*x-r*r);
        debug(z1, z2);
        events.push_back({z1, 1});
        events.push_back({z2, -1});
    }
    events.push_back({0, 0});
    sort(all(events));
    debug(events);
    ll scr = 0, mx = 0;
    for (auto [a, b]: events) {
        scr += b;
        if (a >= 0) mx = max(mx, scr);
    }
    cout << mx << "\n";
}

signed main() {
    fastio();   
    int t = 1;
    //cin >> t;
    while (t--) solve();
}