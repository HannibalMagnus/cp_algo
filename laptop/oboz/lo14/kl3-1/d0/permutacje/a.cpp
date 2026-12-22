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
#define maxn 10'000
typedef long long ll;
typedef long double ld;

bool query(int l, int r, int d) {
    cout << "? " << l << " " << r << " " << d << endl;
    int b;
    cin >> b;
    return b;
}

vector <int> get_possisitions(vector <int> possible, int div, int cnt) {
    debug(possible, div);
    int l = possible[0], r = possible.back();
    if (possible.size() == 1) {
        if (query(l, r, div)) return possible;
        return {};
    }
    // if (possible.size() == 2) {
    //     vector <int> res;
    //     if (query(l, l, div)) {
    //         res.push_back(l);
    //         if (query(r, r, div)) res.push_back(r);
    //     } else res.push_back(r);
    //     return res;
    // }
    vector <int> res;
    int mid = (possible.size() - 1) / 2;
    int midl = possible[mid];
    int midr = possible[mid + 1];
    debug(mid, midl, midr); 
    if (query(l, midl, div)) {
        vector <int> vl;
        for (int i = 0; i <= mid; i++) vl.push_back(possible[i]);
        debug(vl);
        if (vl.size() == 1) res = vl;
        else res = get_possisitions(vl, div, cnt);
    }
    if ((int)res.size() < cnt && (res.size() == 0 || query(midr, r, div))) {
        vector <int> vr;
        for (int i = mid + 1; i < (int)possible.size(); i++) vr.push_back(possible[i]);
        debug(vr);
        if (vr.size() > 1) vr = get_possisitions(vr, div, cnt - res.size());
        for (int i: vr) res.push_back(i);
    }
    debug(res);
    return res;
}

vector <int> perm;

bool prime[maxn + 5];
void generate_prime() {
    int n = arrsize(prime);
    for (int i = 2; i < n; i++) {
        prime[i] ^= 1;
        if (prime[i])
         for (int j = i * i; j < n; j += i)
         prime[j] = 1;
    }
}

vector <int> arithmetic_seq(int n) {
    vector <int> res;
    for (int i = 1; i <= n; i++) res.push_back(i);
    return res;
}

void solve() {
    generate_prime();
    int n;
    cin >> n;
    perm = vector<int>(n + 1, 1);
    for (int i = 2; i <= n; i++) 
     if (prime[i]) {
        vector <int> possible = arithmetic_seq(n);
        int p = i;
        while (p <= n) {
            possible = get_possisitions(possible, p, n / p);
            debug(possible);
            for (int j: possible) perm[j] *= i;
            p *= i;
        }
    }
    cout << "!";
    for (int i = 1; i <= n; i++) cout << " " << perm[i];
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
