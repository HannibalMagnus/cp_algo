#include <iostream>
#include <chrono>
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
#define maxn
typedef long long ll;
typedef long double ld;

vector <int> position;

int query(vector <int> v) {
    string s;
    for (int i = 0; i < (int)position.size(); i++) s.push_back('0');
    for (int i: v) s[position[i]] = '1';
    cout << "? " << s << endl;
    int res;
    cin >> res;
    return res;
}

vector <int> interval(int a, int b) {
    vector <int> res;
    for (int i = a; i <= b; i++) res.push_back(i);
    return res;
}

vector <bool> decode(int start, int end, int ones = -1) {
    if (start > end) return {};
    if (ones == -1) ones = query(interval(start, end));
    int range = end - start + 1;
    if (ones == 0) return vector <bool>(range, false);
    if (ones == range) return vector <bool>(range, true);
    int mid = (end + start) / 2;
    auto v1 = decode(start, mid);
    int v1_ones = 0;
    for (int i: v1) v1_ones += i;
    auto v2 = decode(mid + 1, end, ones - v1_ones);
    vector <bool> res = v1;
    for (bool b: v2) res.push_back(b);
    return res;
}

void solve() {
    srand(chrono::high_resolution_clock::now().time_since_epoch().count());
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) position.push_back(i);
    random_shuffle(all(position));
    auto shuffled_sequence = decode(0, n - 1);
    vector <bool> sequence(n);
    for (int i = 0; i < n; i++) sequence[position[i]] = shuffled_sequence[i];
    cout << "! ";
    for (int i: sequence) cout << i;
    cout << endl;
}

signed main() {
    fastio();
    if (maxn + 0 == 0) cerr << "WARNING - maxn is undefined\n";
    if (maxn + 0 <= 100) cerr << "warning - maxn might be too low\n";
    int t = 1;
    //cin >> t;
    while (t--) solve();
}
